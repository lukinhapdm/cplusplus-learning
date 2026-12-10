/*
Exemplo 2. Visualizando o espaco HSV.
Gera roda_cores.ppm: o angulo em torno do centro e o matiz H, a distancia ao centro e a saturacao S
e o valor V = 1. Embaixo, uma faixa com o gradiente de matiz e outra com o brilho V variando.
Mostra por que HSV e conveniente: H escolhe "qual cor", S "quao pura" e V "quao clara".
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

const double PI = acos(-1.0);

void hsv2rgb(double h, double s, double v, double &r, double &g, double &b)
{
  double c = v * s, x = c * (1 - fabs(fmod(h / 60, 2) - 1)), m = v - c;
  int setor = int(h / 60) % 6;
  double rr[6] = {c, x, 0, 0, x, c}, gg[6] = {x, c, c, x, 0, 0}, bb[6] = {0, 0, x, c, c, x};
  r = rr[setor] + m; g = gg[setor] + m; b = bb[setor] + m;
}

int main()
{
  const int W = 300, H = 380;
  vector<unsigned char> img(W * H * 3, 255);
  auto pinta = [&](int x, int y, double r, double g, double b) {
    unsigned char *p = &img[(y * W + x) * 3];
    p[0] = lround(r * 255); p[1] = lround(g * 255); p[2] = lround(b * 255);
  };
  for (int y = 0; y < 300; y++)
    for (int x = 0; x < W; x++) {
      double dx = x - 150, dy = 150 - y, raio = sqrt(dx * dx + dy * dy);
      if (raio > 140) continue;
      double h = atan2(dy, dx) * 180 / PI; if (h < 0) h += 360;
      double r, g, b; hsv2rgb(h, raio / 140, 1, r, g, b);
      pinta(x, y, r, g, b);
    }
  for (int x = 0; x < W; x++) {
    double r, g, b;
    hsv2rgb(359.9 * x / W, 1, 1, r, g, b);
    for (int y = 310; y < 340; y++) pinta(x, y, r, g, b);
    hsv2rgb(210, 1, double(x) / (W - 1), r, g, b);
    for (int y = 345; y < 375; y++) pinta(x, y, r, g, b);
  }
  ofstream f("roda_cores.ppm", ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Imagem salva em roda_cores.ppm" << endl;
  return 0;
}
