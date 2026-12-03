#include <windows.h>
#include <GL/glut.h>

static GLfloat xRot = 0.0f;
static GLfloat yRot = 0.0f;

void RenderScene()
{
    static GLfloat fElect1 = 0.0f;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Draw the nucleus, then restore its transform after each electron.
    glTranslatef(0.0f, 0.0f, -100.0f);
    glColor3ub(255, 0, 0);
    glutSolidSphere(10.0, 15, 15);
    glColor3ub(255, 255, 0);

    glPushMatrix();
    glRotatef(fElect1, 0.0f, 1.0f, 0.0f);
    glTranslatef(90.0f, 0.0f, 0.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(fElect1, 0.0f, 1.0f, 0.0f);
    glTranslatef(-70.0f, 0.0f, 0.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glRotatef(360.0f - 45.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(fElect1, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, 60.0f);
    glutSolidSphere(6.0, 15, 15);
    glPopMatrix();

    fElect1 += 1.0f;
    if (fElect1 > 360.0f) {
        fElect1 = 0.0f;
    }
    glutSwapBuffers();
}

void SetupRC()
{
    glEnable(GL_DEPTH_TEST);
    glFrontFace(GL_CCW);
    glEnable(GL_CULL_FACE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void SpecialKeys(int key, int, int)
{
    // The worksheet records these angles for the arrow keys.
    switch (key) {
    case GLUT_KEY_UP:
        xRot -= 5.0f;
        break;
    case GLUT_KEY_DOWN:
        xRot += 5.0f;
        break;
    case GLUT_KEY_LEFT:
        yRot -= 5.0f;
        break;
    case GLUT_KEY_RIGHT:
        yRot += 5.0f;
        break;
    default:
        return;
    }

    if (xRot > 356.0f) {
        xRot = 0.0f;
    } else if (xRot < -1.0f) {
        xRot = 355.0f;
    }
    if (yRot > 356.0f) {
        yRot = 0.0f;
    } else if (yRot < -1.0f) {
        yRot = 355.0f;
    }
    glutPostRedisplay();
}

void TimerFunc(int)
{
    // Schedule the next redraw in 100 milliseconds.
    glutPostRedisplay();
    glutTimerFunc(100, TimerFunc, 1);
}

void ChangeSize(int width, int height)
{
    if (width < 1 || height < 1) {
        return;
    }

    // Keep the same scale on both axes when the window changes shape.
    constexpr GLdouble nRange = 100.0;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (width <= height) {
        const GLdouble verticalRange = nRange * height / width;
        glOrtho(-nRange, nRange, verticalRange, -verticalRange, -200.0, 200.0);
    } else {
        const GLdouble horizontalRange = nRange * width / height;
        glOrtho(-horizontalRange, horizontalRange, nRange, -nRange, -200.0, 200.0);
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutCreateWindow("OpenGL Atom");
    glutReshapeFunc(ChangeSize);
    glutSpecialFunc(SpecialKeys);
    glutDisplayFunc(RenderScene);
    glutTimerFunc(500, TimerFunc, 1);
    SetupRC();
    glutMainLoop();
    return 0;
}
