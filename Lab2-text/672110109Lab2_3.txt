#include <windows.h>
#include <GL/glut.h>

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Oblique projection makes the positive Z axis point down and left.
    const GLfloat oblique[] = {
        1.0f, 0.0f, 0.40f, 0.0f,
        0.0f, 1.0f, 0.24f, 0.0f,
        -0.527f, -0.518f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(oblique);

    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_LINES);
    glVertex3f(-20.0f, 0.0f, 0.0f);
    glVertex3f(20.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, -20.0f, 0.0f);
    glVertex3f(0.0f, 20.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, -26.0f);
    glVertex3f(0.0f, 0.0f, 26.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex3f(20.0f, 0.0f, 0.0f);
    glVertex3f(18.8f, 0.45f, 0.0f);
    glVertex3f(18.8f, -0.45f, 0.0f);
    glVertex3f(0.0f, 20.0f, 0.0f);
    glVertex3f(-0.45f, 18.8f, 0.0f);
    glVertex3f(0.45f, 18.8f, 0.0f);
    glVertex3f(0.0f, 0.0f, 26.0f);
    glVertex3f(-0.35f, 0.35f, 24.0f);
    glVertex3f(0.35f, -0.35f, 24.0f);
    glEnd();

    glRasterPos3f(21.0f, 0.0f, 0.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'X');
    glRasterPos3f(0.0f, 21.0f, 0.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Y');
    glRasterPos3f(0.0f, -1.4f, 28.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Z');

    // Place the cube on the rotation axis and set the initial pose from the diagram.
    glTranslatef(6.0f, 6.0f, 6.0f);
    glRotatef(45.0f, 1.0f, 1.0f, 1.0f);
    glRotatef(29.24f, -0.760f, -0.384f, -0.525f);

    // Fill faces to hide rear edges, then draw the visible outline.
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glutSolidCube(8.0);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glutWireCube(8.0);
    glLineWidth(1.0f);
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
    glutCreateWindow("Lab2_3");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutReshapeFunc(ChangeSize);
    glutDisplayFunc(RenderScene);
    glutMainLoop();
    return 0;
}
