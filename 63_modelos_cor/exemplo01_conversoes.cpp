/*
Exemplo 1. Modelos de cor e conversoes.
- RGB: aditivo (luz), usado em monitores. Componentes em [0, 1].
- CMY(K): subtrativo (tinta), usado em impressao. C = 1 - R, M = 1 - G, Y = 1 - B; K = min(C, M, Y).
- HSV: matiz (H, angulo em graus), saturacao (S) e valor/brilho (V); mais intuitivo para escolher cores.
- YIQ / YCbCr: separam luminancia (Y) da crominancia; usados em TV e compressao (JPEG).
  Y = 0.299 R + 0.587 G + 0.114 B (o olho e mais sensivel ao verde).
Converte algumas cores RGB para os outros modelos e volta de HSV para RGB.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace std;

void rgb2hsv(double r, double g, double b, double &h, double &s, double &v)
{
  double mx = max({r, g, b}), mn = min({r, g, b}), d = mx - mn;
  v = mx;
  s = mx == 0 ? 0 : d / mx;
  if (d == 0) h = 0;                                   // cinza: matiz indefinido
  else if (mx == r) h = 60 * fmod((g - b) / d, 6);
  else if (mx == g) h = 60 * ((b - r) / d + 2);
  else h = 60 * ((r - g) / d + 4);
  if (h < 0) h += 360;
}

void hsv2rgb(double h, double s, double v, double &r, double &g, double &b)
{
  double c = v * s, x = c * (1 - fabs(fmod(h / 60, 2) - 1)), m = v - c;
  int setor = int(h / 60) % 6;
  double rr[6] = {c, x, 0, 0, x, c}, gg[6] = {x, c, c, x, 0, 0}, bb[6] = {0, 0, x, c, c, x};
  r = rr[setor] + m; g = gg[setor] + m; b = bb[setor] + m;
}

int main()
{
  double cores[][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {1, 1, 0}, {0.5, 0.5, 0.5}, {1, 0.5, 0.25}};
  printf("     R    G    B |    C    M    Y    K |     H     S     V |    Y     Cb     Cr | HSV->RGB\n");
  for (auto &c : cores) {
    double r = c[0], g = c[1], b = c[2];
    double k = min({1 - r, 1 - g, 1 - b});
    double C = k < 1 ? (1 - r - k) / (1 - k) : 0, M = k < 1 ? (1 - g - k) / (1 - k) : 0, Y = k < 1 ? (1 - b - k) / (1 - k) : 0;
    double h, s, v; rgb2hsv(r, g, b, h, s, v);
    double y = 0.299 * r + 0.587 * g + 0.114 * b, cb = 0.564 * (b - y), cr = 0.713 * (r - y);
    double r2, g2, b2; hsv2rgb(h, s, v, r2, g2, b2);
    printf("%5.2f%5.2f%5.2f |%5.2f%5.2f%5.2f%5.2f |%6.1f%6.2f%6.2f |%5.2f %6.2f %6.2f | %.2f %.2f %.2f\n",
           r, g, b, C, M, Y, k, h, s, v, y, cb, cr, r2, g2, b2);
  }
  return 0;
}
