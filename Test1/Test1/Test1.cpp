//#ifdef _WIN32
//#include <windows.h>
//#endif
//
//#include <GL/glut.h>
//#include <cmath>
//
//constexpr float DEG2RAD = 3.14159265f / 180.0f;
//
//void drawCircle(float radius)
//{
//    glBegin(GL_LINE_LOOP);
//    for (int i = 0; i < 360; ++i) {
//        const float degInRad = i * DEG2RAD;
//        glVertex2f(std::cos(degInRad) * radius, std::sin(degInRad) * radius);
//    }
//    glEnd();
//}
//
//void RenderScene()
//{
//    glClear(GL_COLOR_BUFFER_BIT);
//    glColor3f(1.0f, 0.0f, 0.0f);
//    drawCircle(5.0f);
//    glFlush();
//}
//
//void init()
//{
//    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
//    glMatrixMode(GL_PROJECTION);
//    glLoadIdentity();
//    glOrtho(-10.0, 10.0, -10.0, 10.0, -10.0, 10.0);
//    glMatrixMode(GL_MODELVIEW);
//}
//
//int main(int argc, char** argv)
//{
//    glutInit(&argc, argv);
//    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
//    glutInitWindowPosition(100, 100);
//    glutInitWindowSize(320, 320);
//    glutCreateWindow("GLUT Tutorial");
//    init();
//    glutDisplayFunc(RenderScene);
//    glutMainLoop();
//    return 0;
//}



#include <windows.h>
#include <GL/glut.h>

constexpr GLfloat squareSize = 25.0f;
GLfloat x = 0.0f;
GLfloat y = 0.0f;
GLfloat xStep = 1.0f;
GLfloat yStep = 1.0f;
GLfloat windowWidth = 100.0f;
GLfloat windowHeight = 100.0f;

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0f, 0.0f, 0.0f);
    glRectf(x, y, x + squareSize, y - squareSize);
    glutSwapBuffers();
}

void Advance(GLfloat& position, GLfloat& step, GLfloat minimum, GLfloat maximum)
{
    position += step;
    if (position >= maximum) {
        position = maximum;
        step = -1.0f;
    } else if (position <= minimum) {
        position = minimum;
        step = 1.0f;
    }
}

void TimerFunction(int)
{
    Advance(x, xStep, -windowWidth, windowWidth - squareSize);
    Advance(y, yStep, -windowHeight + squareSize, windowHeight);
    glutPostRedisplay();
    glutTimerFunc(33, TimerFunction, 0);
}

void ChangeSize(GLsizei width, GLsizei height)
{
    glViewport(0, 0, width, height);
    const GLfloat aspectRatio = static_cast<GLfloat>(width > 0 ? width : 1) /
                                static_cast<GLfloat>(height > 0 ? height : 1);
    windowWidth = aspectRatio > 1.0f ? 100.0f * aspectRatio : 100.0f;
    windowHeight = aspectRatio < 1.0f ? 100.0f / aspectRatio : 100.0f;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-windowWidth, windowWidth, -windowHeight, windowHeight, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutCreateWindow("Bounce");
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutTimerFunc(33, TimerFunction, 0);
    glutMainLoop();
    return 0;
}
