#include <windows.h>
#include <GL/glut.h>

const GLfloat cross[][2] = {
    {0, 68}, {24, 68}, {24, 92}, {72, 92}, {72, 68}, {96, 68},
    {96, 20}, {72, 20}, {72, -4}, {24, -4}, {24, 20}, {0, 20}
};

const GLfloat cubeOutline[][2] = {
    {0, 0}, {70, 0}, {92, 22}, {92, 102}, {22, 102}, {0, 80}
};

const GLfloat cubeEdges[][2] = {
    {0, 80}, {70, 80}, {70, 0}, {70, 80}, {70, 80}, {92, 102}
};

const GLfloat star[][2] = {
    {0, 56}, {48, 56}, {63, 102}, {78, 56}, {126, 56},
    {87, 28}, {102, -18}, {63, 10}, {24, -18}, {39, 28}
};

const GLfloat lightning[][2] = {
    {0, 79}, {44, 97}, {67, 69}, {58, 66}, {86, 44},
    {77, 40}, {113, 0}, {52, 30}, {63, 35}, {26, 53}, {39, 59}
};

template <unsigned N>
void DrawShape(GLenum mode, const GLfloat (&vertices)[N][2], GLfloat offset)
{
    glBegin(mode);
    for (const auto& vertex : vertices) {
        glVertex2f(vertex[0] + offset, vertex[1]);
    }
    glEnd();
}

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 0.0f, 0.0f);
    DrawShape(GL_LINE_LOOP, cross, 22.0f);
    DrawShape(GL_LINE_LOOP, cubeOutline, 175.0f);
    DrawShape(GL_LINES, cubeEdges, 175.0f);
    DrawShape(GL_LINE_LOOP, star, 307.0f);
    DrawShape(GL_LINE_LOOP, lightning, 463.0f);
    glFlush();
}

void ChangeSize(int width, int height)
{
    if (width < 1 || height < 1) {
        return;
    }

    glViewport(0, 0, width, height);
    const double aspect = static_cast<double>(width) / height;
    const double halfWidth = aspect > 3.0 ? 100.0 * aspect : 300.0;
    const double halfHeight = halfWidth / aspect;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(300.0 - halfWidth, 300.0 + halfWidth,
            42.0 - halfHeight, 42.0 + halfHeight, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 300);
    glutCreateWindow("Lab1_4");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutMainLoop();
    return 0;
}
