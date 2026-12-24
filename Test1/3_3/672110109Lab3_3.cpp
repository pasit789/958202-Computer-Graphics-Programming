#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

namespace {
float angle = 0.0f;
float cameraX = 0.0f;
float cameraZ = 20.0f;
float lookX = 0.0f;
float lookZ = -1.0f;

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(cameraX, 0.0, cameraZ,
              cameraX + lookX, 0.0, cameraZ + lookZ,
              0.0, 1.0, 0.0);
    glColor3f(0.0f, 0.0f, 1.0f);
    glutWireTorus(0.5, 3.0, 25, 50);
    glutSwapBuffers();
}

void Reshape(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(width) / height, 1.0, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

void OrientMe(float turn)
{
    angle += turn;
    lookX = std::sin(angle);
    lookZ = -std::cos(angle);
}

void MoveMeFlat(float distance)
{
    cameraX += distance * lookX;
    cameraZ += distance * lookZ;
}

void ProcessNormalKeys(unsigned char key, int, int)
{
    if (key == 27) {
        std::exit(EXIT_SUCCESS);
    }
}

void ProcessSpecialKeys(int key, int, int)
{
    switch (key) {
    case GLUT_KEY_LEFT:
        OrientMe(-0.2f);
        break;
    case GLUT_KEY_RIGHT:
        OrientMe(0.2f);
        break;
    case GLUT_KEY_UP:
        MoveMeFlat(1.0f);
        break;
    case GLUT_KEY_DOWN:
        MoveMeFlat(-2.0f);
        break;
    default:
        return;
    }
    glutPostRedisplay();
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(640, 480);
    glutCreateWindow("The camera viewing program");
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(ProcessNormalKeys);
    glutSpecialFunc(ProcessSpecialKeys);
    glutMainLoop();
    return 0;
}
