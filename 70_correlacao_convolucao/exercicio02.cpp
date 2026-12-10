/*
Exercicio 2. Agucamento (sharpening): mascara de nitidez (unsharp masking) e high-boost.
    borrada  = gaussiana(f)
    mascara  = f - borrada            (detalhes / altas frequencias)
    g        = f + k * mascara        (k = 1: unsharp masking; k > 1: high-boost)
Alternativa com o Laplaciano: g = f - c * laplaciano(f).
Aplica k = 1 e k = 3 em uma versao borrada da cena e mede a "nitidez" pela media do |gradiente|.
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

// convolucao 2D: g(x, y) = soma_{i,j} k(i, j) * f(x - i, y - j)  (mascara "espelhada"), borda replicada
Imagem convolucao(const Imagem &f, const vector<vector<double>> &k)
{
  int r = k.size() / 2;
  Imagem g(f.w, f.h);
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      double s = 0;
      for (int j = -r; j <= r; j++)
        for (int i = -r; i <= r; i++) s += k[j + r][i + r] * f.get(x - i, y - j);
      g(x, y) = s;
    }
  return g;
}

double nitidez(const Imagem &im)                 // media de |gradiente| com diferencas centrais
{
  double s = 0;
  for (int y = 1; y < im.h - 1; y++)
    for (int x = 1; x < im.w - 1; x++) {
      double gx = (im.get(x + 1, y) - im.get(x - 1, y)) / 2, gy = (im.get(x, y + 1) - im.get(x, y - 1)) / 2;
      s += sqrt(gx * gx + gy * gy);
    }
  return s / ((im.w - 2) * (im.h - 2));
}

int main()
{
  vector<vector<double>> g(5, vector<double>(5));
  double soma = 0;
  for (int j = -2; j <= 2; j++)
    for (int i = -2; i <= 2; i++) soma += g[j + 2][i + 2] = exp(-(i * i + j * j) / 2.0);
  for (auto &l : g) for (double &v : l) v /= soma;

  Imagem f = convolucao(cenaTeste(), g);         // imagem de entrada levemente desfocada
  Imagem borrada = convolucao(f, g);
  printf("Entrada:          nitidez %.3f\n", nitidez(f));
  for (double k : {1.0, 3.0}) {
    Imagem r = f;
    for (size_t i = 0; i < r.p.size(); i++) r.p[i] = max(0.0, min(255.0, f.p[i] + k * (f.p[i] - borrada.p[i])));
    printf("k = %.0f (%s): nitidez %.3f\n", k, k == 1 ? "unsharp  " : "high-boost", nitidez(r));
    salvaPGM(r, k == 1 ? "unsharp.pgm" : "high_boost.pgm");
  }
  salvaPGM(f, "entrada_desfocada.pgm");
  return 0;
}
