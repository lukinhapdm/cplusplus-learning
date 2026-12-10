/*
Exercicio 2. Animacao e interacao com GLUT.
- Um quadrado gira continuamente (glutTimerFunc a cada ~16 ms, cerca de 60 quadros por segundo).
- Teclas: espaco pausa/continua, + e - mudam a velocidade, r/g/b trocam a cor, ESC sai.
- Clique com o botao esquerdo move o quadrado para a posicao do mouse.
Usa buffer duplo (GLUT_DOUBLE + glutSwapBuffers) para evitar que a imagem "pisque".
Compilar (Linux): g++ -std=c++17 arquivo.cpp -o programa -lGL -lGLU -lglut
*/
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

float angulo = 0, velocidade = 2, px = 0, py = 0, cor[3] = {1, 0.5f, 0};
bool pausado = false;
int largura = 500, altura = 500;

void display()
{
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();
  glTranslatef(px, py, 0);           // as transformacoes sao aplicadas na ordem inversa da escrita:
  glRotatef(angulo, 0, 0, 1);        // primeiro gira em torno da origem, depois translada
  glColor3fv(cor);
  glBegin(GL_QUADS);
  glVertex2f(-0.2f, -0.2f); glVertex2f(0.2f, -0.2f); glVertex2f(0.2f, 0.2f); glVertex2f(-0.2f, 0.2f);
  glEnd();
  glutSwapBuffers();                 // troca o buffer de tras (desenhado) pelo da frente (visivel)
}

void timer(int)
{
  if (!pausado) angulo += velocidade;
  glutPostRedisplay();               // pede um novo display
  glutTimerFunc(16, timer, 0);
}

void teclado(unsigned char t, int, int)
{
  switch (t) {
    case ' ': pausado = !pausado; break;
    case '+': velocidade += 1; break;
    case '-': velocidade -= 1; break;
    case 'r': cor[0] = 1; cor[1] = 0; cor[2] = 0; break;
    case 'g': cor[0] = 0; cor[1] = 1; cor[2] = 0; break;
    case 'b': cor[0] = 0; cor[1] = 0; cor[2] = 1; break;
    case 27: exit(0);
  }
}

void mouse(int botao, int estado, int x, int y)
{
  // converte pixels (origem no canto superior esquerdo) para coordenadas [-1, 1]
  if (botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) {
    px = 2.0f * x / largura - 1;
    py = 1 - 2.0f * y / altura;
  }
}

void reshape(int w, int h) { largura = w; altura = h; glViewport(0, 0, w, h); }

int main(int argc, char **argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(largura, altura);
  glutCreateWindow("Exercicio 2 - Animacao");
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(teclado);
  glutMouseFunc(mouse);
  glutTimerFunc(16, timer, 0);
  glutMainLoop();
  return 0;
}
