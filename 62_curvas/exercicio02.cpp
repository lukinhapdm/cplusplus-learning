/*
Exercicio 2. Desenhar em uma imagem PPM, para os mesmos pontos de controle:
- Bezier de grau n usando todos os pontos (vermelho): passa so pelo primeiro e pelo ultimo;
- spline de Catmull-Rom (verde): passa por todos os pontos;
- B-spline cubica uniforme (azul): mais suave, nao passa pelos pontos.
Os pontos de controle aparecem como quadrados pretos. Resultado em curvas.ppm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

struct P { double x, y; };
P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
P operator*(double k, P a) { return {k * a.x, k * a.y}; }

const int W = 500, H = 300;
vector<unsigned char> img(W * H * 3, 255);

void pinta(P p, int r, int g, int b)
{
  int x = lround(p.x), y = lround(p.y);
  if (x < 0 || y < 0 || x >= W || y >= H) return;
  unsigned char *q = &img[(y * W + x) * 3];
  q[0] = r; q[1] = g; q[2] = b;
}

P bezier(vector<P> p, double t)
{
  for (int r = 1; r < (int)p.size(); r++)
    for (int i = 0; i < (int)p.size() - r; i++) p[i] = (1 - t) * p[i] + t * p[i + 1];
  return p[0];
}

P catmull(const vector<P> &p, int i, double t)
{
  double t2 = t * t, t3 = t2 * t;
  P t0 = 0.5 * (p[i + 1] - p[i - 1]), t1 = 0.5 * (p[i + 2] - p[i]);
  return (2 * t3 - 3 * t2 + 1) * p[i] + (t3 - 2 * t2 + t) * t0 + (-2 * t3 + 3 * t2) * p[i + 1] + (t3 - t2) * t1;
}

P bspline(const vector<P> &p, int i, double t)
{
  double t2 = t * t, t3 = t2 * t;
  return ((1 - t) * (1 - t) * (1 - t) / 6) * p[i - 1] + ((3 * t3 - 6 * t2 + 4) / 6) * p[i] +
         ((-3 * t3 + 3 * t2 + 3 * t + 1) / 6) * p[i + 1] + (t3 / 6) * p[i + 2];
}

int main()
{
  vector<P> pts = {{30, 250}, {100, 60}, {190, 220}, {280, 50}, {370, 240}, {470, 80}};
  // para Catmull-Rom e B-spline cobrirem as pontas, repete o primeiro e o ultimo ponto
  vector<P> ext = pts;
  ext.insert(ext.begin(), pts.front());
  ext.push_back(pts.back());

  for (double t = 0; t <= 1; t += 0.0005) pinta(bezier(pts, t), 220, 0, 0);
  for (int i = 1; i + 2 < (int)ext.size(); i++)
    for (double t = 0; t <= 1; t += 0.002) {
      pinta(catmull(ext, i, t), 0, 160, 0);
      pinta(bspline(ext, i, t), 0, 0, 220);
    }
  for (P p : pts)
    for (int dx = -3; dx <= 3; dx++)
      for (int dy = -3; dy <= 3; dy++) pinta({p.x + dx, p.y + dy}, 0, 0, 0);

  ofstream f("curvas.ppm", ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Curvas salvas em curvas.ppm" << endl;
  return 0;
}
