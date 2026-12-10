/*
Exercicio 2. Espaco CIE L*a*b* e diferenca perceptual de cores.
- RGB -> XYZ (linearizando o sRGB) -> L*a*b*, com branco de referencia D65.
- Delta E (CIE76) = distancia euclidiana em Lab: ~1 e o limiar do perceptivel, > 10 e bem diferente.
Comparar pares de cores com a mesma distancia em RGB e mostrar que a distancia percebida (Delta E) muda.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

double lin(double c) { return c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4); }
double f(double t) { return t > 216.0 / 24389 ? cbrt(t) : (24389.0 / 27 * t + 16) / 116; }

void rgb2lab(double r, double g, double b, double &L, double &A, double &B)
{
  r = lin(r); g = lin(g); b = lin(b);
  double X = 0.4124 * r + 0.3576 * g + 0.1805 * b;
  double Y = 0.2126 * r + 0.7152 * g + 0.0722 * b;
  double Z = 0.0193 * r + 0.1192 * g + 0.9505 * b;
  double fx = f(X / 0.95047), fy = f(Y / 1.0), fz = f(Z / 1.08883);
  L = 116 * fy - 16; A = 500 * (fx - fy); B = 200 * (fy - fz);
}

int main()
{
  // cada par difere de 0.1 em um unico canal RGB
  double pares[][6] = {{0.0, 0.0, 0.0, 0.1, 0.0, 0.0},  {0.9, 0.0, 0.0, 1.0, 0.0, 0.0},
                       {0.0, 0.0, 0.0, 0.0, 0.1, 0.0},  {0.0, 0.9, 0.0, 0.0, 1.0, 0.0},
                       {0.0, 0.0, 0.0, 0.0, 0.0, 0.1},  {0.0, 0.0, 0.9, 0.0, 0.0, 1.0}};
  printf("Cor 1             Cor 2             dist RGB  Delta E\n");
  for (auto &p : pares) {
    double l1, a1, b1, l2, a2, b2;
    rgb2lab(p[0], p[1], p[2], l1, a1, b1);
    rgb2lab(p[3], p[4], p[5], l2, a2, b2);
    double de = sqrt((l1 - l2) * (l1 - l2) + (a1 - a2) * (a1 - a2) + (b1 - b2) * (b1 - b2));
    printf("(%.1f,%.1f,%.1f)   (%.1f,%.1f,%.1f)   %.2f      %6.2f\n", p[0], p[1], p[2], p[3], p[4], p[5], 0.1, de);
  }
  printf("Conclusao: RGB nao e perceptualmente uniforme; Lab aproxima a percepcao humana.\n");
  return 0;
}
