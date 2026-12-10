/*
Exercicio 1. Desenhar uma casa usando primitivas do OpenGL:
parede (GL_QUADS), telhado (GL_TRIANGLES), porta e janela (GL_QUADS) e contorno (GL_LINE_LOOP).
Usar gluOrtho2D(0, 100, 0, 100) para trabalhar em coordenadas de 0 a 100.
Compilar (Linux): g++ -std=c++17 arquivo.cpp -o programa -lGL -lGLU -lglut
*/
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void retangulo(float x0, float y0, float x1, float y1, GLenum tipo)
{
  glBegin(tipo);
  glVertex2f(x0, y0); glVertex2f(x1, y0); glVertex2f(x1, y1); glVertex2f(x0, y1);
  glEnd();
}

void display()
{
  glClear(GL_COLOR_BUFFER_BIT);
  glColor3f(0.3f, 0.7f, 0.3f); retangulo(0, 0, 100, 20, GL_QUADS);       // grama
  glColor3f(0.95f, 0.85f, 0.6f); retangulo(25, 20, 75, 55, GL_QUADS);    // parede
  glColor3f(0.7f, 0.2f, 0.15f);                                          // telhado
  glBegin(GL_TRIANGLES); glVertex2f(20, 55); glVertex2f(80, 55); glVertex2f(50, 80); glEnd();
  glColor3f(0.45f, 0.25f, 0.1f); retangulo(32, 20, 44, 42, GL_QUADS);    // porta
  glColor3f(0.6f, 0.8f, 1.0f); retangulo(55, 32, 68, 45, GL_QUADS);      // janela
  glColor3f(0, 0, 0); glLineWidth(2);
  retangulo(25, 20, 75, 55, GL_LINE_LOOP);                               // contornos
  retangulo(55, 32, 68, 45, GL_LINE_LOOP);
  glBegin(GL_LINES); glVertex2f(61.5f, 32); glVertex2f(61.5f, 45); glVertex2f(55, 38.5f); glVertex2f(68, 38.5f); glEnd();
  glFlush();
}

int main(int argc, char **argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(500, 500);
  glutCreateWindow("Exercicio 1 - Casa");
  glClearColor(0.75f, 0.9f, 1, 1);
  glMatrixMode(GL_PROJECTION);
  gluOrtho2D(0, 100, 0, 100);
  glutDisplayFunc(display);
  glutMainLoop();
  return 0;
}
