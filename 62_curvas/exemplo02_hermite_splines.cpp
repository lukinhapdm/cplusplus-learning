/*
Exemplo 2. Curvas de Hermite e splines.
- Hermite cubica: definida por dois pontos P0, P1 e as tangentes T0, T1 nesses pontos.
    H(t) = h00(t) P0 + h10(t) T0 + h01(t) P1 + h11(t) T1
    h00 = 2t^3 - 3t^2 + 1, h10 = t^3 - 2t^2 + t, h01 = -2t^3 + 3t^2, h11 = t^3 - t^2
- Spline de Catmull-Rom: trechos de Hermite que passam por todos os pontos, com Ti = (P(i+1) - P(i-1)) / 2
  (continuidade C1, interpolante).
- B-spline cubica uniforme: aproxima (nao passa pelos pontos), mas tem continuidade C2;
  controle local: mover um ponto altera so 4 trechos.
Imprime pontos das duas splines para os mesmos pontos de controle.
*/
#include <iostream>
#include <vector>
#include <cstdio>
using namespace std;

struct P { double x, y; };
P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
P operator*(double k, P a) { return {k * a.x, k * a.y}; }

P hermite(P p0, P t0, P p1, P t1, double t)
{
  double t2 = t * t, t3 = t2 * t;
  return (2 * t3 - 3 * t2 + 1) * p0 + (t3 - 2 * t2 + t) * t0 + (-2 * t3 + 3 * t2) * p1 + (t3 - t2) * t1;
}

P catmullRom(const vector<P> &p, int i, double t)      // trecho entre p[i] e p[i+1]
{
  P t0 = 0.5 * (p[i + 1] - p[i - 1]), t1 = 0.5 * (p[i + 2] - p[i]);
  return hermite(p[i], t0, p[i + 1], t1, t);
}

P bspline(const vector<P> &p, int i, double t)         // trecho controlado por p[i-1]..p[i+2]
{
  double t2 = t * t, t3 = t2 * t;
  double b0 = (1 - t) * (1 - t) * (1 - t) / 6, b1 = (3 * t3 - 6 * t2 + 4) / 6;
  double b2 = (-3 * t3 + 3 * t2 + 3 * t + 1) / 6, b3 = t3 / 6;
  return b0 * p[i - 1] + b1 * p[i] + b2 * p[i + 1] + b3 * p[i + 2];
}

int main()
{
  vector<P> pts = {{0, 0}, {1, 2}, {3, 3}, {4, 1}, {6, 2}, {7, 0}};
  printf("Hermite de (0,0) a (4,0) com T0 = (0,4) e T1 = (0,-4):\n");
  for (double t = 0; t <= 1.0001; t += 0.25) {
    P h = hermite({0, 0}, {0, 4}, {4, 0}, {0, -4}, t);
    printf("  t=%.2f (%.2f, %.2f)\n", t, h.x, h.y);
  }
  printf("\nTrecho  t     Catmull-Rom      B-spline\n");
  for (int i = 1; i + 2 < (int)pts.size(); i++)
    for (double t = 0; t < 0.99; t += 0.5) {
      P c = catmullRom(pts, i, t), b = bspline(pts, i, t);
      printf("  %d    %.1f  (%5.2f, %5.2f)  (%5.2f, %5.2f)\n", i, t, c.x, c.y, b.x, b.y);
    }
  printf("\nCatmull-Rom em t = 0 coincide com o ponto de controle; a B-spline nao.\n");
  return 0;
}
