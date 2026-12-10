/*
Exercicio 1. Subdivisao de uma curva de Bezier com de Casteljau.
Os pontos intermediarios de de Casteljau em t dividem a curva em duas curvas de Bezier do mesmo grau:
- esquerda: P_0^(0), P_0^(1), ..., P_0^(n)       (primeiro ponto de cada nivel)
- direita:  P_0^(n), P_1^(n-1), ..., P_n^(0)     (ultimo ponto de cada nivel)
Subdividir uma cubica em t = 0.5 e verificar que a metade esquerda em s coincide com a curva original em t = s/2.
*/
#include <iostream>
#include <vector>
#include <cstdio>
using namespace std;

struct P { double x, y; };
P lerp(P a, P b, double t) { return {(1 - t) * a.x + t * b.x, (1 - t) * a.y + t * b.y}; }

P casteljau(vector<P> p, double t)
{
  for (int r = 1; r < (int)p.size(); r++)
    for (int i = 0; i < (int)p.size() - r; i++) p[i] = lerp(p[i], p[i + 1], t);
  return p[0];
}

void subdivide(vector<P> p, double t, vector<P> &esq, vector<P> &dir)
{
  int n = p.size() - 1;
  esq.assign(n + 1, {0, 0}); dir.assign(n + 1, {0, 0});
  esq[0] = p[0]; dir[n] = p[n];
  for (int r = 1; r <= n; r++) {
    for (int i = 0; i <= n - r; i++) p[i] = lerp(p[i], p[i + 1], t);
    esq[r] = p[0];
    dir[n - r] = p[n - r];
  }
}

int main()
{
  vector<P> c = {{0, 0}, {1, 3}, {4, 3}, {5, 0}}, esq, dir;
  subdivide(c, 0.5, esq, dir);
  printf("Esquerda:"); for (P p : esq) printf(" (%.3f, %.3f)", p.x, p.y);
  printf("\nDireita: "); for (P p : dir) printf(" (%.3f, %.3f)", p.x, p.y);
  printf("\n\n   s   esquerda(s)       original(s/2)\n");
  for (double s = 0; s <= 1.0001; s += 0.25) {
    P a = casteljau(esq, s), b = casteljau(c, s / 2);
    printf("%.2f  (%.3f, %.3f)  (%.3f, %.3f)\n", s, a.x, a.y, b.x, b.y);
  }
  return 0;
}
