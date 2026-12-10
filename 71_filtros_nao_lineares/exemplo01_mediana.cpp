/*
Exemplo 1. Filtro da mediana (filtro de ordem / nao linear).
Filtros nao lineares nao sao convolucoes: o resultado depende da ORDENACAO dos valores da janela.
- Mediana: ordena os n x n valores da vizinhanca e pega o do meio.
  Remove ruido impulsivo (sal e pimenta) quase por completo e preserva bordas, porque valores
  extremos isolados nunca ficam no meio da lista. A media, ao contrario, espalha o ruido e borra as bordas.
Compara media 3x3 e mediana 3x3 em uma imagem com 10% de sal e pimenta (erro RMSE em relacao a original).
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

// ruido sal e pimenta: uma fracao 'prob' dos pixels vira 0 ou 255
void salPimenta(Imagem &im, double prob, unsigned semente)
{
  mt19937 rng(semente);
  uniform_real_distribution<double> U(0, 1);
  for (double &v : im.p) {
    double u = U(rng);
    if (u < prob / 2) v = 0; else if (u < prob) v = 255;
  }
}

double rmse(const Imagem &a, const Imagem &b)
{
  double s = 0;
  for (size_t i = 0; i < a.p.size(); i++) s += (a.p[i] - b.p[i]) * (a.p[i] - b.p[i]);
  return sqrt(s / a.p.size());
}

Imagem filtroMedia(const Imagem &f, int r)
{
  Imagem g(f.w, f.h);
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      double s = 0;
      for (int j = -r; j <= r; j++) for (int i = -r; i <= r; i++) s += f.get(x + i, y + j);
      g(x, y) = s / ((2 * r + 1) * (2 * r + 1));
    }
  return g;
}

Imagem filtroMediana(const Imagem &f, int r)
{
  Imagem g(f.w, f.h);
  vector<double> jan;
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      jan.clear();
      for (int j = -r; j <= r; j++) for (int i = -r; i <= r; i++) jan.push_back(f.get(x + i, y + j));
      nth_element(jan.begin(), jan.begin() + jan.size() / 2, jan.end());   // O(n) em vez de ordenar tudo
      g(x, y) = jan[jan.size() / 2];
    }
  return g;
}

int main()
{
  Imagem limpa = cenaTeste(), ruidosa = limpa;
  salPimenta(ruidosa, 0.10, 5);
  Imagem me = filtroMedia(ruidosa, 1), md = filtroMediana(ruidosa, 1);
  printf("RMSE ruidosa: %6.2f\nRMSE media:   %6.2f\nRMSE mediana: %6.2f\n", rmse(ruidosa, limpa), rmse(me, limpa), rmse(md, limpa));
  salvaPGM(ruidosa, "sal_pimenta.pgm");
  salvaPGM(me, "media_3x3.pgm");
  salvaPGM(md, "mediana_3x3.pgm");
  return 0;
}
