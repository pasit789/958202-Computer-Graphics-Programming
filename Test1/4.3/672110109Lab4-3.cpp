#include <windows.h>
#include <GL/glut.h>

namespace {
void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glShadeModel(GL_SMOOTH);
    glBegin(GL_TRIANGLES);
    glColor3ub(255, 0, 0);
    glVertex3f(0.0f, 200.0f, 0.0f);
    glColor3ub(0, 255, 0);
    glVertex3f(200.0f, -70.0f, 0.0f);
    glColor3ub(0, 0, 255);
    glVertex3f(-200.0f, -70.0f, 0.0f);
    glEnd();
    glutSwapBuffers();
}

void ChangeSize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }

    const GLdouble aspect = static_cast<GLdouble>(width) / height;
    const GLdouble halfWidth = aspect > 1.0 ? 250.0 * aspect : 250.0;
    const GLdouble halfHeight = halfWidth / aspect;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, 1.0, -1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("RGB Triangle");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutReshapeFunc(ChangeSize);
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
