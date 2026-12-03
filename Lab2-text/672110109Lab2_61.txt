#include <windows.h>
#include <GL/glut.h>
#include <cmath>

namespace {
void DrawCircle(float radius)
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 64; ++i) {
        const float angle = 6.2831853f * i / 64.0f;
        glVertex2f(radius * std::cos(angle), radius * std::sin(angle));
    }
    glEnd();
}

void DrawAxes()
{
    glBegin(GL_LINES);
    glColor3f(0.9f, 0.0f, 0.0f);
    glVertex2f(-14.0f, 0.0f);
    glVertex2f(14.0f, 0.0f);
    glColor3f(0.52f, 0.68f, 0.27f);
    glVertex2f(0.0f, -13.0f);
    glVertex2f(0.0f, 21.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.9f, 0.0f, 0.0f);
    glVertex2f(14.0f, 0.0f);
    glVertex2f(12.0f, 1.0f);
    glVertex2f(12.0f, -1.0f);
    glColor3f(0.52f, 0.68f, 0.27f);
    glVertex2f(0.0f, 21.0f);
    glVertex2f(-1.0f, 19.0f);
    glVertex2f(1.0f, 19.0f);
    glEnd();
}

void DrawSquare()
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(-6.0f, -6.0f);
    glVertex2f(6.0f, -6.0f);
    glVertex2f(6.0f, 6.0f);
    glVertex2f(-6.0f, 6.0f);
    glEnd();
}

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(-38.0f, 0.0f, 0.0f);
    DrawAxes();
    glColor3f(0.0f, 0.0f, 0.0f);
    DrawSquare();
    // (a) Keep the square at the origin and move the circle up.
    glTranslatef(0.0f, 14.0f, 0.0f);
    DrawCircle(4.5f);
    glPopMatrix();

    glPushMatrix();
    DrawAxes();
    glColor3f(0.0f, 0.0f, 0.0f);
    DrawSquare();
    // (b) Keep the square at the origin and move the circle left.
    glTranslatef(-12.5f, 0.0f, 0.0f);
    DrawCircle(4.5f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(38.0f, 0.0f, 0.0f);
    DrawAxes();
    glColor3f(0.0f, 0.0f, 0.0f);
    DrawCircle(4.5f);
    // (c) Rotate the square around its center, then move it up and right.
    glTranslatef(11.0f, 12.0f, 0.0f);
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    DrawSquare();
    glPopMatrix();

    glutSwapBuffers();
}

void ChangeSize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }
    const double aspect = static_cast<double>(width) / height;
    const double halfHeight = 22.0 > 62.0 / aspect ? 22.0 : 62.0 / aspect;
    const double halfWidth = halfHeight * aspect;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, 3.0 - halfHeight, 3.0 + halfHeight, -80.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(930, 330);
    glutCreateWindow("Lab2_61");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glutReshapeFunc(ChangeSize);
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
