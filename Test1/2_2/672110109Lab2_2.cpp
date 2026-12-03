#include <windows.h>
#include <GL/glut.h>

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Oblique projection makes the positive Z axis point down and left.
    const GLfloat oblique[] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        -0.45f, -0.45f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(oblique);

    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_LINES);
    glVertex3f(-22.0f, 0.0f, 0.0f);
    glVertex3f(22.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, -20.0f, 0.0f);
    glVertex3f(0.0f, 20.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, -24.0f);
    glVertex3f(0.0f, 0.0f, 24.0f);
    glEnd();

    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x00FF);
    glutWireCube(8.0);
    glDisable(GL_LINE_STIPPLE);

    // Translate the cube 10 units along the positive Y axis.
    glTranslatef(0.0f, 10.0f, 0.0f);

    // Fill faces to hide rear edges, then draw the visible outline.
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glutSolidCube(8.0);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glColor3f(0.0f, 0.0f, 0.0f);
    glutWireCube(8.0);
    glDisable(GL_DEPTH_TEST);

    glutSwapBuffers();
}

void ChangeSize(int width, int height)
{
    if (width < 1 || height < 1) {
        return;
    }
    glViewport(0, 0, width, height);
    const double aspect = static_cast<double>(width) / height;
    const double halfWidth = aspect > 1.0 ? 24.0 * aspect : 24.0;
    const double halfHeight = halfWidth / aspect;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -50.0, 50.0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(480, 480);
    glutCreateWindow("Lab2_2");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutReshapeFunc(ChangeSize);
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
