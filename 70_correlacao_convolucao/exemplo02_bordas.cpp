/*
Exemplo 2. Filtros passa-alta e deteccao de bordas.
Bordas sao variacoes bruscas de intensidade -> derivadas.
- Primeira derivada (gradiente) com Sobel:
    Gx = [-1 0 1; -2 0 2; -1 0 1],  Gy = [-1 -2 -1; 0 0 0; 1 2 1]
  magnitude |G| = sqrt(Gx^2 + Gy^2) e direcao atan2(Gy, Gx). Bordas: |G| acima de um limiar.
- Segunda derivada com Laplaciano [0 1 0; 1 -4 1; 0 1 0]: borda onde o sinal troca (cruzamento por zero);
  muito sensivel a ruido.
Saidas: sobel_x.pgm, sobel_y.pgm, gradiente.pgm, bordas.pgm e laplaciano.pgm.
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

Imagem visualiza(const Imagem &im)               // valores com sinal -> 128 = zero
{
  Imagem r = im;
  for (double &v : r.p) v = 128 + v / 4;
  return r;
}

int main()
{
  Imagem im = cenaTeste();
  // a convolucao espelha a mascara; por isso os sinais aparecem invertidos em relacao a correlacao
  vector<vector<double>> sx = {{1, 0, -1}, {2, 0, -2}, {1, 0, -1}};
  vector<vector<double>> sy = {{1, 2, 1}, {0, 0, 0}, {-1, -2, -1}};
  vector<vector<double>> lap = {{0, 1, 0}, {1, -4, 1}, {0, 1, 0}};
  Imagem gx = convolucao(im, sx), gy = convolucao(im, sy), mag(im.w, im.h), bordas(im.w, im.h);
  for (size_t i = 0; i < im.p.size(); i++) {
    mag.p[i] = sqrt(gx.p[i] * gx.p[i] + gy.p[i] * gy.p[i]);
    bordas.p[i] = mag.p[i] > 100 ? 255 : 0;
  }
  printf("Gradiente em (64, 32) (borda superior do retangulo): Gx = %.0f, Gy = %.0f\n", gx(64, 32), gy(64, 32));
  salvaPGM(visualiza(gx), "sobel_x.pgm");
  salvaPGM(visualiza(gy), "sobel_y.pgm");
  salvaPGM(mag, "gradiente.pgm");
  salvaPGM(bordas, "bordas.pgm");
  salvaPGM(visualiza(convolucao(im, lap)), "laplaciano.pgm");
  return 0;
}
