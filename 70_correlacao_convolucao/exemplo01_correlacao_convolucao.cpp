/*
Exemplo 1. Correlacao, convolucao e filtros de suavizacao (passa-baixa).
- Correlacao:  g(x) = soma_i k(i) f(x + i)   -> "desliza" a mascara sobre a imagem.
- Convolucao:  g(x) = soma_i k(i) f(x - i)   -> o mesmo, mas com a mascara espelhada (rotacionada 180 graus).
  Para mascaras simetricas (media, gaussiana) as duas sao iguais.
  Resposta ao impulso: a convolucao de um impulso devolve a propria mascara; a correlacao, a mascara invertida.
- Filtro da media (box) n x n: todos os pesos 1/n^2. Gaussiano: pesos exp(-(x^2+y^2) / (2 sigma^2)), normalizados;
  suaviza com menos artefatos e e separavel (2D = 1D na horizontal seguido de 1D na vertical).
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

vector<vector<double>> gaussiana(int r, double sigma)
{
  vector<vector<double>> k(2 * r + 1, vector<double>(2 * r + 1));
  double s = 0;
  for (int j = -r; j <= r; j++)
    for (int i = -r; i <= r; i++) s += k[j + r][i + r] = exp(-(i * i + j * j) / (2 * sigma * sigma));
  for (auto &l : k) for (double &v : l) v /= s;
  return k;
}

int main()
{
  // 1D: resposta ao impulso com mascara assimetrica
  vector<double> f = {0, 0, 0, 1, 0, 0, 0}, k = {1, 2, 3};
  printf("Impulso:     "); for (double v : f) printf("%2.0f", v);
  printf("\nCorrelacao:  ");
  for (int x = 0; x < 7; x++) { double s = 0; for (int i = -1; i <= 1; i++) if (x + i >= 0 && x + i < 7) s += k[i + 1] * f[x + i]; printf("%2.0f", s); }
  printf("\nConvolucao:  ");
  for (int x = 0; x < 7; x++) { double s = 0; for (int i = -1; i <= 1; i++) if (x - i >= 0 && x - i < 7) s += k[i + 1] * f[x - i]; printf("%2.0f", s); }
  printf("\n\nMascara gaussiana 5x5 (sigma = 1):\n");
  auto g = gaussiana(2, 1);
  for (auto &l : g) { for (double v : l) printf("%7.4f", v); printf("\n"); }

  Imagem im = cenaTeste();
  mt19937 rng(7);
  normal_distribution<double> ruido(0, 25);
  for (double &v : im.p) v += ruido(rng);
  salvaPGM(im, "ruidosa.pgm");
  vector<vector<double>> media(5, vector<double>(5, 1.0 / 25));
  salvaPGM(convolucao(im, media), "media_5x5.pgm");
  salvaPGM(convolucao(im, gaussiana(2, 1)), "gaussiana_5x5.pgm");
  return 0;
}
