#include <windows.h>
#include <GL/glut.h>

namespace {
void Init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT1);
    glEnable(GL_DEPTH_TEST);

    const GLfloat specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat diffuse[] = {1.0f, 0.0f, 0.0f, 1.0f};
    const GLfloat ambient[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat lightSpecular[] = {1.0f, 1.0f, 1.0f, 0.0f};
    const GLfloat lightAmbient[] = {1.0f, 0.5f, 0.0f, 0.0f};

    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialf(GL_FRONT, GL_SHININESS, 10.0f);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lightSpecular);
    glLightfv(GL_LIGHT1, GL_AMBIENT, lightAmbient);
}

void ChangeSize(GLsizei width, GLsizei height)
{
    if (width <= 0 || height <= 0) {
        return;
    }
    glViewport(0, 0, width, height);
    const GLdouble aspect = static_cast<GLdouble>(width) / height;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0, aspect, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0);
    const GLfloat lightPosition[] = {-1.0f, 2.0f, 0.0f, 0.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, lightPosition);

    glPushMatrix();
    glTranslatef(0.1f, 0.1f, 0.0f);
    glutSolidCube(0.2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.2f, 0.5f, 0.2f);
    glutSolidSphere(0.2, 100, 100);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.2f, -0.5f, -0.8f);
    glutSolidSphere(0.2, 100, 100);
    glPopMatrix();

    glutSwapBuffers();
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowPosition(10, 10);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Perspective Projections");
    Init();
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutMainLoop();
    return 0;
}
