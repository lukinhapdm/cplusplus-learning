/*
Exercicio 1. Outros filtros de ordem e ruidos diferentes.
Na janela ordenada v[0] <= ... <= v[n-1]:
- minimo v[0]: remove "sal" (pontos claros);   maximo v[n-1]: remove "pimenta" (pontos escuros);
- ponto medio (v[0] + v[n-1]) / 2: bom para ruido uniforme;
- media alfa-aparada: descarta d/2 menores e d/2 maiores e tira a media do resto
  (entre a media e a mediana: bom para ruido misto gaussiano + impulsivo).
Mede o RMSE de cada filtro 3x3 para ruido so sal, so pimenta, gaussiano e misto.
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

// tipo: 0 = min, 1 = max, 2 = ponto medio, 3 = mediana, 4 = alfa-aparada (d = 4), 5 = media
Imagem ordem(const Imagem &f, int tipo)
{
  Imagem g(f.w, f.h);
  vector<double> v(9);
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      int k = 0;
      for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) v[k++] = f.get(x + i, y + j);
      sort(v.begin(), v.end());
      double r = 0;
      if (tipo == 0) r = v[0];
      else if (tipo == 1) r = v[8];
      else if (tipo == 2) r = (v[0] + v[8]) / 2;
      else if (tipo == 3) r = v[4];
      else if (tipo == 4) { for (int i = 2; i < 7; i++) r += v[i]; r /= 5; }
      else { for (double a : v) r += a; r /= 9; }
      g(x, y) = r;
    }
  return g;
}

int main()
{
  Imagem limpa = cenaTeste();
  mt19937 rng(11);
  normal_distribution<double> N(0, 15);
  uniform_real_distribution<double> U(0, 1);
  Imagem ruidos[4] = {limpa, limpa, limpa, limpa};
  for (size_t i = 0; i < limpa.p.size(); i++) {
    double u = U(rng);
    if (u < 0.08) ruidos[0].p[i] = 255;                   // sal
    if (u < 0.08) ruidos[1].p[i] = 0;                     // pimenta
    ruidos[2].p[i] += N(rng);                             // gaussiano
    ruidos[3].p[i] = u < 0.05 ? (u < 0.025 ? 0 : 255) : limpa.p[i] + N(rng);   // misto
  }
  const char *nr[4] = {"sal", "pimenta", "gaussiano", "misto"};
  const char *nf[6] = {"min", "max", "pt.medio", "mediana", "alfa-apar", "media"};
  printf("%-10s ruidosa", "");
  for (auto n : nf) printf(" %9s", n);
  printf("\n");
  for (int r = 0; r < 4; r++) {
    printf("%-10s %7.1f", nr[r], rmse(ruidos[r], limpa));
    for (int t = 0; t < 6; t++) printf(" %9.1f", rmse(ordem(ruidos[r], t), limpa));
    printf("\n");
  }
  return 0;
}
