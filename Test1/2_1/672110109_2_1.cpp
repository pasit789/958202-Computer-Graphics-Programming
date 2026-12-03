#include <windows.h>
#include <GL/glut.h>

namespace {
constexpr GLfloat orbitAngle = 30.0f;

void Init()
{
    glClearColor(0.0f, 0.0f, 1.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-100.0, 100.0, -100.0, 100.0, -100.0, 100.0);
}

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3ub(255, 0, 0);
    glutSolidSphere(10.0, 15, 15);

    glColor3ub(255, 255, 0);
    glPushMatrix();
    glRotatef(orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(90.0f, 0.0f, 0.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(-70.0f, 0.0f, 0.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 60.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    glutSwapBuffers();
}

}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(320, 320);
    glutCreateWindow("Lab2_1");
    Init();
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
