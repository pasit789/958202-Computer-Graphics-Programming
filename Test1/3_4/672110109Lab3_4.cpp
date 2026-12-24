#include <windows.h>
#include <GL/glut.h>

namespace {
enum class View { Orthographic, Perspective, Camera };
View currentView = View::Orthographic;

constexpr GLfloat cellSize = 0.72f;
constexpr int rows = 7;
constexpr int columns = 5;

struct Letter {
    const char* pixels[rows];
    GLfloat color[3];
};

const Letter name[] = {
    {{"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."}, {1.0f, 0.38f, 0.63f}},
    {{".....", ".....", ".###.", "....#", ".####", "#...#", ".####"}, {1.0f, 0.79f, 0.28f}},
    {{".....", ".....", ".####", "#....", ".###.", "....#", "####."}, {0.44f, 0.94f, 0.56f}},
    {{"..#..", ".....", ".##..", "..#..", "..#..", "..#..", ".###."}, {0.37f, 0.80f, 1.0f}},
    {{".#...", ".#...", "####.", ".#...", ".#...", ".#..#", "..##."}, {0.83f, 0.61f, 1.0f}}
};

void DrawName()
{
    constexpr int letterCount = sizeof(name) / sizeof(name[0]);
    constexpr GLfloat spacing = columns + 1.0f;
    constexpr GLfloat centerColumn = (letterCount - 1) * spacing / 2.0f
                                    + (columns - 1) / 2.0f;

    for (int letter = 0; letter < letterCount; ++letter) {
        glColor3fv(name[letter].color);
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (name[letter].pixels[row][column] == '#') {
                    glPushMatrix();
                    glTranslatef((letter * spacing + column - centerColumn) * cellSize,
                                 ((rows - 1) / 2.0f - row) * cellSize, 0.0f);
                    glScalef(cellSize, cellSize, 1.25f);
                    glutWireCube(1.0);
                    glPopMatrix();
                }
            }
        }
    }
}

void RenderScene()
{
    const int width = glutGet(GLUT_WINDOW_WIDTH);
    const int height = glutGet(GLUT_WINDOW_HEIGHT);
    if (width <= 0 || height <= 0) {
        return;
    }

    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT);
    const GLdouble aspect = static_cast<GLdouble>(width) / height;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (currentView == View::Orthographic) {
        // A: Keep the letters' proportions when the window changes shape.
        const GLdouble halfWidth = aspect > 1.6 ? 8.0 * aspect : 12.8;
        const GLdouble halfHeight = halfWidth / aspect;
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -34.0, 34.0);
    } else {
        // B and C: The camera distance makes depth affect the projected size.
        gluPerspective(52.0, aspect, 1.4, 180.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    if (currentView == View::Perspective) {
        glTranslatef(0.0f, 0.0f, -31.0f);
    } else if (currentView == View::Camera) {
        // C: Look at the name from above and to its right.
        gluLookAt(11.0, 8.0, 27.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    }

    DrawName();
    glutSwapBuffers();
}

void KeyInput(unsigned char key, int, int)
{
    switch (key) {
    case 'a': case 'A':
        currentView = View::Orthographic;
        glutSetWindowTitle("Pasit - A: Orthographic");
        break;
    case 'b': case 'B':
        currentView = View::Perspective;
        glutSetWindowTitle("Pasit - B: Perspective");
        break;
    case 'c': case 'C':
        currentView = View::Camera;
        glutSetWindowTitle("Pasit - C: Camera view");
        break;
    default:
        return;
    }
    glutPostRedisplay();
}
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 500);
    glutCreateWindow("Pasit - A: Orthographic");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutDisplayFunc(RenderScene);
    glutKeyboardFunc(KeyInput);
    glutMainLoop();
    return 0;
}
