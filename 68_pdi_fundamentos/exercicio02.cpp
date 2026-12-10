/*
Exercicio 2. Redimensionamento com interpolacao.
Ampliar 4x um recorte 64x64 da cena (regiao do anel) com:
- vizinho mais proximo: copia o pixel mais proximo -> bordas serrilhadas;
- bilinear: media ponderada dos 4 vizinhos -> mais suave, levemente borrada.
Mapeamento inverso: para cada pixel (x', y') da saida, procura a posicao (x'/4, y'/4) na entrada.
Saidas: zoom_vizinho.pgm e zoom_bilinear.pgm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <random>
using namespace std;

// imagem em tons de cinza: valores em double (0 = preto, 255 = branco)
struct Imagem {
  int w, h;
  vector<double> p;
  Imagem(int w = 0, int h = 0, double v = 0) : w(w), h(h), p(w * h, v) {}
  double &operator()(int x, int y) { return p[y * w + x]; }
  double get(int x, int y) const                   // fora da imagem: replica a borda
  {
    x = max(0, min(w - 1, x)); y = max(0, min(h - 1, y));
    return p[y * w + x];
  }
};

void salvaPGM(const Imagem &im, const string &nome)
{
  ofstream f(nome, ios::binary);
  f << "P5\n" << im.w << " " << im.h << "\n255\n";
  for (double v : im.p) f.put((char)(unsigned char)lround(max(0.0, min(255.0, v))));
  cout << "Salvo " << nome << endl;
}

// cena sintetica de teste: fundo em gradiente, retangulo claro, disco escuro e um anel claro
Imagem cenaTeste(int w = 256, int h = 256)
{
  Imagem im(w, h);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      double v = 60 + 60.0 * x / w;
      if (x > w / 8 && x < w / 2 && y > h / 8 && y < h / 2) v = 200;
      double dx = x - 0.68 * w, dy = y - 0.66 * h, r = sqrt(dx * dx + dy * dy);
      if (r < w / 5.0) v = 30;
      if (fabs(r - w / 5.0 - 10) < 3) v = 230;
      im(x, y) = v;
    }
  return im;
}

double bilinear(const Imagem &im, double x, double y)
{
  int x0 = floor(x), y0 = floor(y);
  double a = x - x0, b = y - y0;
  return (1 - a) * (1 - b) * im.get(x0, y0) + a * (1 - b) * im.get(x0 + 1, y0) +
         (1 - a) * b * im.get(x0, y0 + 1) + a * b * im.get(x0 + 1, y0 + 1);
}

int main()
{
  Imagem cena = cenaTeste(), rec(64, 64);
  for (int y = 0; y < 64; y++)
    for (int x = 0; x < 64; x++) rec(x, y) = cena(x + 190, y + 150);
  const int F = 4;
  Imagem viz(64 * F, 64 * F), bil(64 * F, 64 * F);
  for (int y = 0; y < 64 * F; y++)
    for (int x = 0; x < 64 * F; x++) {
      double sx = (x + 0.5) / F - 0.5, sy = (y + 0.5) / F - 0.5;   // alinha os centros dos pixels
      viz(x, y) = rec.get(lround(sx), lround(sy));
      bil(x, y) = bilinear(rec, sx, sy);
    }
  salvaPGM(viz, "zoom_vizinho.pgm");
  salvaPGM(bil, "zoom_bilinear.pgm");
  return 0;
}
