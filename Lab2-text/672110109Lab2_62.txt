#include <windows.h>
#include <GL/glut.h>

namespace {
constexpr GLdouble cubeSize = 40.0;

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Draw the original cube as a dashed reference outline.
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(3, 0x5555);
    glColor3ub(255, 0, 0);
    glutWireCube(40);
    glDisable(GL_LINE_STIPPLE);

    // Match the transformation call order shown in the worksheet photo.
    glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(55.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -5.0f, -20.0f);
    glColor3ub(0, 255, 0);
    glutWireCube(20);

    glutSwapBuffers();
}

void ChangeSize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }

    const double aspect = static_cast<double>(width) / height;
    const double halfWidth = aspect > 1.0 ? 100.0 * aspect : 100.0;
    const double halfHeight = halfWidth / aspect;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -100.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(320, 320);
    glutCreateWindow("GLUT Tutorial");
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glutReshapeFunc(ChangeSize);
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
