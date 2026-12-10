/*
Exemplo 1. Introducao ao OpenGL com GLUT (freeglut).
- OpenGL e uma API para desenhar primitivas (pontos, linhas, triangulos) usando a GPU.
- Ele nao cria janelas: quem faz isso e uma biblioteca auxiliar (aqui, GLUT).
- OpenGL e uma maquina de estados: glColor, glLineWidth etc. valem ate serem trocados.
- Fluxo tipico: glutInit -> criar janela -> registrar callbacks (display, teclado) -> glutMainLoop.
Desenha um triangulo com uma cor em cada vertice (as cores sao interpoladas no interior).
Compilar (Linux):   g++ -std=c++17 arquivo.cpp -o programa -lGL -lGLU -lglut
Compilar (Windows): g++ -std=c++17 arquivo.cpp -o programa.exe -lfreeglut -lopengl32 -lglu32
Compilar (macOS):   g++ -std=c++17 arquivo.cpp -o programa -framework OpenGL -framework GLUT
*/
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void display()
{
  glClear(GL_COLOR_BUFFER_BIT);        // limpa a tela com a cor de fundo
  glBegin(GL_TRIANGLES);               // cada 3 vertices formam um triangulo
  glColor3f(1, 0, 0); glVertex2f(-0.6f, -0.5f);
  glColor3f(0, 1, 0); glVertex2f( 0.6f, -0.5f);
  glColor3f(0, 0, 1); glVertex2f( 0.0f,  0.6f);
  glEnd();
  glFlush();                           // envia os comandos para a GPU
}

void teclado(unsigned char tecla, int, int)
{
  if (tecla == 27 || tecla == 'q') exit(0);   // ESC ou q fecha
}

int main(int argc, char **argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(500, 500);
  glutCreateWindow("Exemplo 1 - Triangulo");
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);       // cor de fundo
  // por padrao a janela mostra o quadrado [-1, 1] x [-1, 1] (coordenadas normalizadas)
  glutDisplayFunc(display);
  glutKeyboardFunc(teclado);
  glutMainLoop();                             // laco de eventos: nunca retorna
  return 0;
}
