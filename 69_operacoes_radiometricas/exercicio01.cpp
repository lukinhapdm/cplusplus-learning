/*
Exercicio 1. Equalizacao de histograma.
Uma imagem com baixo contraste concentra o histograma em poucos niveis. A equalizacao usa a
funcao de distribuicao acumulada (CDF) como transformacao:
    s = round(255 * (cdf(r) - cdf_min) / (N - cdf_min))
espalhando os niveis por toda a faixa [0, 255] (histograma resultante aproximadamente uniforme).
Gera uma imagem escura e de baixo contraste, equaliza e compara faixa e desvio padrao.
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

void estatisticas(const char *nome, const Imagem &im)
{
  double mn = 255, mx = 0, s = 0, s2 = 0;
  for (double v : im.p) { mn = min(mn, v); mx = max(mx, v); s += v; s2 += v * v; }
  double m = s / im.p.size();
  printf("%-12s faixa [%3.0f, %3.0f]  media %6.1f  desvio %5.1f\n", nome, mn, mx, m, sqrt(s2 / im.p.size() - m * m));
}

int main()
{
  Imagem im = cenaTeste();
  for (double &v : im.p) v = round(40 + v * 0.25);       // comprime a faixa [30, 230] para ~[48, 98]: escura e sem contraste
  vector<int> hist(256, 0);
  for (double v : im.p) hist[(int)v]++;
  vector<double> cdf(256);
  double acum = 0, cdfMin = -1;
  for (int r = 0; r < 256; r++) {
    acum += hist[r]; cdf[r] = acum;
    if (cdfMin < 0 && hist[r] > 0) cdfMin = acum;
  }
  double N = im.p.size();
  Imagem eq = im;
  for (double &v : eq.p) v = round(255 * (cdf[(int)v] - cdfMin) / (N - cdfMin));
  estatisticas("Original", im);
  estatisticas("Equalizada", eq);
  salvaPGM(im, "baixo_contraste.pgm");
  salvaPGM(eq, "equalizada.pgm");
  return 0;
}
