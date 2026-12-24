#include <windows.h>
#include <GL/glut.h>
#include <cmath>
int startTime;
void init(void)
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    GLfloat ambient[] = {0.24725f, 0.1995f, 0.0745f, 1.0f};
    GLfloat diffuse[] = {0.75164f, 0.60648f, 0.22648f, 1.0f};
    GLfloat specular[] = {0.628281f, 0.555802f, 0.366065f, 1.0f};
    GLfloat position0[] = {150.0f, 150.0f, 150.0f, 0.0f};
    GLfloat specref[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    // Set the ambient, diffuse and specular light components.
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position0);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT, GL_SPECULAR,specref);
    glMateriali(GL_FRONT,GL_SHININESS,2);
}
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    glLoadIdentity();
    gluLookAt(0.0, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    const GLfloat seconds = (glutGet(GLUT_ELAPSED_TIME) - startTime) / 1000.0f;
    // Rotate the lit cube at a steady speed.
    glRotatef(std::fmod(42.0f + 18.0f * seconds, 360.0f), 1.0f, 0.0f, 1.0f);
    glutSolidCube(2.0);
    glutSwapBuffers();
}
void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-1.0, 1.0, -1.0, 1.0, 1.5, 20.0);
    glMatrixMode(GL_MODELVIEW);
}
void timer(int)
{
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(640, 480);
    glutCreateWindow("Light Example");
    init();
    startTime = glutGet(GLUT_ELAPSED_TIME);
    glutDisplayFunc(display);
    glutTimerFunc(16, timer, 0);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
