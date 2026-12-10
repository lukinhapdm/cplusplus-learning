/*
Exemplo 1. Transformacoes geometricas 2D em coordenadas homogeneas.
- Ponto (x, y) vira (x, y, 1): assim a translacao tambem vira multiplicacao de matriz 3x3.
- Translacao T(tx,ty), escala S(sx,sy), rotacao R(theta) (anti-horario), cisalhamento Sh(kx,ky).
- Composicao: M = A * B aplica primeiro B e depois A (a ordem importa: R*T != T*R).
Aplica as transformacoes a um quadrado unitario e imprime os vertices resultantes.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

const double PI = acos(-1.0);
struct Mat3 { double m[3][3]; };

Mat3 identidade() { return {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}}; }
Mat3 translacao(double tx, double ty) { return {{{1, 0, tx}, {0, 1, ty}, {0, 0, 1}}}; }
Mat3 escala(double sx, double sy) { return {{{sx, 0, 0}, {0, sy, 0}, {0, 0, 1}}}; }
Mat3 rotacao(double graus)
{
  double a = graus * PI / 180, c = cos(a), s = sin(a);
  return {{{c, -s, 0}, {s, c, 0}, {0, 0, 1}}};
}
Mat3 cisalhamento(double kx, double ky) { return {{{1, kx, 0}, {ky, 1, 0}, {0, 0, 1}}}; }

Mat3 operator*(const Mat3 &A, const Mat3 &B)
{
  Mat3 C{};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      for (int k = 0; k < 3; k++) C.m[i][j] += A.m[i][k] * B.m[k][j];
  return C;
}

void aplica(const char *nome, const Mat3 &M)
{
  double q[4][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};
  printf("%-28s", nome);
  for (auto &p : q) {
    double x = M.m[0][0] * p[0] + M.m[0][1] * p[1] + M.m[0][2];
    double y = M.m[1][0] * p[0] + M.m[1][1] * p[1] + M.m[1][2];
    printf(" (%5.2f,%5.2f)", x, y);
  }
  printf("\n");
}

int main()
{
  aplica("Original", identidade());
  aplica("Translacao (2, 1)", translacao(2, 1));
  aplica("Escala (2, 0.5)", escala(2, 0.5));
  aplica("Rotacao 90 graus", rotacao(90));
  aplica("Cisalhamento kx = 1", cisalhamento(1, 0));
  aplica("T(2,1) * R(90)", translacao(2, 1) * rotacao(90));   // gira, depois translada
  aplica("R(90) * T(2,1)", rotacao(90) * translacao(2, 1));   // translada, depois gira
  return 0;
}
