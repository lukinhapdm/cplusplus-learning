/*
Exemplo 2. Primitivas do OpenGL e sistema de coordenadas.
- Primitivas: GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLES,
  GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, GL_QUADS (legado), GL_POLYGON (legado).
- gluOrtho2D(esq, dir, baixo, cima) define a janela do mundo mostrada na tela (projecao ortografica).
- glutReshapeFunc e chamada quando a janela muda de tamanho: ajusta viewport e projecao.
Mostra seis primitivas lado a lado, usando os mesmos 5 vertices em cada uma.
Compilar (Linux): g++ -std=c++17 arquivo.cpp -o programa -lGL -lGLU -lglut
*/
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>

const float PI = 3.14159265f;

const GLenum tipos[] = {GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLE_FAN, GL_POLYGON};

void pentagono(GLenum tipo, float cx, float cy)
{
  glBegin(tipo);
  for (int i = 0; i < 5; i++) {
    float a = 2 * PI * i / 5 + PI / 2;
    glVertex2f(cx + 40 * cos(a), cy + 40 * sin(a));
  }
  glEnd();
}

void display()
{
  glClear(GL_COLOR_BUFFER_BIT);
  glPointSize(6);
  glLineWidth(2);
  for (int i = 0; i < 6; i++) {
    glColor3f(0.2f + 0.15f * i, 0.8f - 0.1f * i, 0.5f);
    pentagono(tipos[i], 60 + 120 * (i % 3), 180 - 120 * (i / 3));   // grade 3 x 2
  }
  glFlush();
}

void reshape(int w, int h)
{
  glViewport(0, 0, w, h);              // area da janela usada para desenhar (em pixels)
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0, 360, 0, 240);          // coordenadas de mundo: x em [0, 360], y em [0, 240]
  glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(720, 480);
  glutCreateWindow("Exemplo 2 - Primitivas");
  glClearColor(1, 1, 1, 1);
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMainLoop();
  return 0;
}
