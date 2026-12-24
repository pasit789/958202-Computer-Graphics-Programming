#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {
constexpr double pi = 3.14159265358979324;
int p = 6;
int q = 4;
GLfloat xAngle = 150.0f;
GLfloat yAngle = 60.0f;
GLfloat zAngle = 0.0f;
std::vector<GLfloat> vertices;

void FillVertexArray()
{
    vertices.clear();
    vertices.reserve(3 * static_cast<std::size_t>(p + 1) * (q + 1));
    for (int j = 0; j <= q; ++j) {
        const GLfloat height = -1.0f + 2.0f * j / q;
        for (int i = 0; i <= p; ++i) {
            const double angle = (-1.0 + 2.0 * i / p) * pi;
            vertices.push_back(static_cast<GLfloat>(std::cos(angle)));
            vertices.push_back(static_cast<GLfloat>(std::sin(angle)));
            vertices.push_back(height);
        }
    }
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());
}

void DrawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0, 0.0, 4.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glRotatef(zAngle, 0.0f, 0.0f, 1.0f);
    glRotatef(yAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(xAngle, 1.0f, 0.0f, 0.0f);

    const int ringSize = p + 1;
    for (int j = 0; j < q; ++j) {
        glBegin(GL_TRIANGLE_STRIP);
        for (int i = 0; i <= p; ++i) {
            glArrayElement((j + 1) * ringSize + i);
            glArrayElement(j * ringSize + i);
        }
        glEnd();
    }
    glutSwapBuffers();
}

void Resize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, static_cast<double>(width) / height, 1.0, 50.0);
    glMatrixMode(GL_MODELVIEW);
}

void KeyInput(unsigned char key, int, int)
{
    GLfloat* angle;
    switch (key) {
    case 27:
        std::exit(EXIT_SUCCESS);
    case 'x': case 'X':
        angle = &xAngle;
        break;
    case 'y': case 'Y':
        angle = &yAngle;
        break;
    case 'z': case 'Z':
        angle = &zAngle;
        break;
    default:
        return;
    }

    const GLfloat step = key >= 'a' ? 5.0f : -5.0f;
    *angle = std::fmod(*angle + step + 360.0f, 360.0f);
    glutPostRedisplay();
}

void SpecialKeyInput(int key, int, int)
{
    switch (key) {
    case GLUT_KEY_LEFT:
        if (p <= 3) {
            return;
        }
        --p;
        break;
    case GLUT_KEY_RIGHT:
        ++p;
        break;
    case GLUT_KEY_DOWN:
        if (q <= 3) {
            return;
        }
        --q;
        break;
    case GLUT_KEY_UP:
        ++q;
        break;
    default:
        return;
    }
    FillVertexArray();
    glutPostRedisplay();
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("cylinder.cpp");
    glEnableClientState(GL_VERTEX_ARRAY);
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glColor3f(0.0f, 0.0f, 1.0f);
    FillVertexArray();
    glutDisplayFunc(DrawScene);
    glutReshapeFunc(Resize);
    glutKeyboardFunc(KeyInput);
    glutSpecialFunc(SpecialKeyInput);
    glutMainLoop();
    return 0;
}
