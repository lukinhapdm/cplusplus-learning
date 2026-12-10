/*
Exercicio 1. Rotacao e escala em torno de um ponto qualquer (pivo).
Rotacionar um triangulo de 45 graus em torno do seu centroide c e depois dobrar o seu tamanho em torno
do mesmo ponto. Matriz composta: M = T(c) * S(2) * R(45) * T(-c).
Mostrar que o centroide nao se move e que a area fica 4 vezes maior.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

const double PI = acos(-1.0);
struct Mat3 { double m[3][3]; };

Mat3 operator*(const Mat3 &A, const Mat3 &B)
{
  Mat3 C{};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      for (int k = 0; k < 3; k++) C.m[i][j] += A.m[i][k] * B.m[k][j];
  return C;
}
Mat3 T(double tx, double ty) { return {{{1, 0, tx}, {0, 1, ty}, {0, 0, 1}}}; }
Mat3 S(double s) { return {{{s, 0, 0}, {0, s, 0}, {0, 0, 1}}}; }
Mat3 R(double g) { double a = g * PI / 180; return {{{cos(a), -sin(a), 0}, {sin(a), cos(a), 0}, {0, 0, 1}}}; }

double area(double p[3][2])
{
  return fabs((p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[2][0] - p[0][0]) * (p[1][1] - p[0][1])) / 2;
}

int main()
{
  double tri[3][2] = {{2, 1}, {5, 1}, {3, 4}};
  double cx = (2 + 5 + 3) / 3.0, cy = (1 + 1 + 4) / 3.0;
  Mat3 M = T(cx, cy) * S(2) * R(45) * T(-cx, -cy);

  double novo[3][2];
  for (int i = 0; i < 3; i++) {
    novo[i][0] = M.m[0][0] * tri[i][0] + M.m[0][1] * tri[i][1] + M.m[0][2];
    novo[i][1] = M.m[1][0] * tri[i][0] + M.m[1][1] * tri[i][1] + M.m[1][2];
    printf("(%.2f, %.2f) -> (%.2f, %.2f)\n", tri[i][0], tri[i][1], novo[i][0], novo[i][1]);
  }
  printf("Centroide antes: (%.2f, %.2f)  depois: (%.2f, %.2f)\n", cx, cy,
         (novo[0][0] + novo[1][0] + novo[2][0]) / 3, (novo[0][1] + novo[1][1] + novo[2][1]) / 3);
  printf("Area antes: %.2f  depois: %.2f\n", area(tri), area(novo));
  return 0;
}
