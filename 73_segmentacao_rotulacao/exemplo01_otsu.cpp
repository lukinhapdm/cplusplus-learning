/*
Exemplo 1. Segmentacao por limiarizacao global: metodo de Otsu.
Segmentar = dividir a imagem em regioes (ex.: objeto x fundo). Com um limiar T: pixel >= T -> objeto.
Otsu escolhe T automaticamente a partir do histograma, maximizando a variancia ENTRE as classes:
    sigma_B^2(T) = w0(T) w1(T) (mu0(T) - mu1(T))^2
w0, w1 = fracao de pixels abaixo/acima de T; mu0, mu1 = medias de cada classe.
Funciona bem com histograma bimodal (dois picos). Imagem de teste: objetos claros com ruido sobre fundo escuro.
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

int otsu(const Imagem &im, double &melhorVar)
{
  vector<double> hist(256, 0);
  for (double v : im.p) hist[(int)max(0.0, min(255.0, round(v)))]++;
  double N = im.p.size(), somaTotal = 0;
  for (int i = 0; i < 256; i++) somaTotal += i * hist[i];
  double w0 = 0, soma0 = 0;
  int T = 0; melhorVar = -1;
  for (int t = 0; t < 256; t++) {
    w0 += hist[t]; soma0 += t * hist[t];                // classe 0 = niveis 0..t
    if (w0 == 0 || w0 == N) continue;
    double mu0 = soma0 / w0, mu1 = (somaTotal - soma0) / (N - w0);
    double var = (w0 / N) * (1 - w0 / N) * (mu0 - mu1) * (mu0 - mu1);
    if (var > melhorVar) { melhorVar = var; T = t + 1; }
  }
  return T;                                             // objeto: valor >= T
}

int main()
{
  const int S = 256;
  Imagem im(S, S, 70);
  for (int y = 0; y < S; y++)
    for (int x = 0; x < S; x++) {
      if ((x - 80) * (x - 80) + (y - 90) * (y - 90) < 40 * 40) im(x, y) = 170;
      if (x > 140 && x < 230 && y > 150 && y < 220) im(x, y) = 170;
    }
  mt19937 rng(4);
  normal_distribution<double> ruido(0, 20);
  for (double &v : im.p) v = max(0.0, min(255.0, v + ruido(rng)));
  double var;
  int T = otsu(im, var);
  printf("Limiar de Otsu: %d (medias reais 70 e 170, ponto medio 120)\n", T);
  Imagem seg = im;
  for (double &v : seg.p) v = v >= T ? 255 : 0;
  salvaPGM(im, "entrada.pgm");
  salvaPGM(seg, "otsu.pgm");
  return 0;
}
