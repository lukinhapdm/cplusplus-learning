/*
Exemplo 1. Algoritmo de de Casteljau e curvas de Bezier.
- Curva de Bezier de grau n com pontos de controle P0..Pn: B(t) = soma C(n,i) t^i (1-t)^(n-i) Pi, t em [0,1].
- De Casteljau calcula B(t) so com interpolacoes lineares repetidas (numericamente estavel):
    P_i^(0) = P_i,  P_i^(r) = (1 - t) P_i^(r-1) + t P_(i+1)^(r-1)   -> B(t) = P_0^(n)
- Propriedades: passa por P0 e Pn, e tangente a P0P1 e P(n-1)Pn, fica dentro do fecho convexo dos pontos.
Compara de Casteljau com a forma de Bernstein e desenha a curva cubica em bezier.ppm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdio>
using namespace std;

struct P { double x, y; };
P lerp(P a, P b, double t) { return {(1 - t) * a.x + t * b.x, (1 - t) * a.y + t * b.y}; }

P casteljau(vector<P> pts, double t)
{
  for (int r = 1; r < (int)pts.size(); r++)            // n niveis de interpolacao
    for (int i = 0; i < (int)pts.size() - r; i++) pts[i] = lerp(pts[i], pts[i + 1], t);
  return pts[0];
}

double binomial(int n, int k) { double r = 1; for (int i = 1; i <= k; i++) r = r * (n - k + i) / i; return r; }

P bernstein(const vector<P> &pts, double t)
{
  int n = pts.size() - 1;
  P r = {0, 0};
  for (int i = 0; i <= n; i++) {
    double b = binomial(n, i) * pow(t, i) * pow(1 - t, n - i);
    r.x += b * pts[i].x; r.y += b * pts[i].y;
  }
  return r;
}

int main()
{
  vector<P> ctrl = {{20, 280}, {80, 20}, {220, 20}, {280, 280}};
  printf("   t   de Casteljau        Bernstein\n");
  for (double t = 0; t <= 1.0001; t += 0.25) {
    P a = casteljau(ctrl, t), b = bernstein(ctrl, t);
    printf("%.2f  (%6.2f,%6.2f)  (%6.2f,%6.2f)\n", t, a.x, a.y, b.x, b.y);
  }

  const int W = 300, H = 300;
  vector<unsigned char> img(W * H * 3, 255);
  auto pinta = [&](P p, int r, int g, int b) {
    int x = lround(p.x), y = lround(p.y);
    if (x >= 0 && y >= 0 && x < W && y < H) { img[(y * W + x) * 3] = r; img[(y * W + x) * 3 + 1] = g; img[(y * W + x) * 3 + 2] = b; }
  };
  for (int i = 0; i + 1 < (int)ctrl.size(); i++)                  // poligono de controle (cinza)
    for (double t = 0; t <= 1; t += 0.002) pinta(lerp(ctrl[i], ctrl[i + 1], t), 170, 170, 170);
  for (double t = 0; t <= 1; t += 0.0005) pinta(casteljau(ctrl, t), 200, 0, 0);   // curva (vermelho)
  ofstream f("bezier.ppm", ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Curva salva em bezier.ppm" << endl;
  return 0;
}
