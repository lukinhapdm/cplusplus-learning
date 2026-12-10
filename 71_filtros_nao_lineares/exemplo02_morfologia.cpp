/*
Exemplo 2. Morfologia matematica (operadores nao lineares baseados em min/max).
Com elemento estruturante B (aqui um quadrado 3x3 ou disco):
- Erosao   (f - B)(x) = min dos valores sob B  -> encolhe objetos claros, remove pontos claros pequenos.
- Dilatacao (f + B)(x) = max dos valores sob B -> expande objetos claros, fecha buracos pequenos.
- Abertura  = erosao seguida de dilatacao  -> remove detalhes claros menores que B, mantem o tamanho do resto.
- Fechamento = dilatacao seguida de erosao -> preenche buracos/frestas escuros menores que B.
Em imagens binarias (0/255) min/max equivalem a E/OU. Aplica em uma imagem binaria com ruido.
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

// elemento estruturante: disco de raio r
Imagem morfo(const Imagem &f, int r, bool dilata)
{
  Imagem g(f.w, f.h);
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      double v = dilata ? 0 : 255;
      for (int j = -r; j <= r; j++)
        for (int i = -r; i <= r; i++) {
          if (i * i + j * j > r * r) continue;
          double p = f.get(x + i, y + j);
          v = dilata ? max(v, p) : min(v, p);
        }
      g(x, y) = v;
    }
  return g;
}
Imagem erosao(const Imagem &f, int r) { return morfo(f, r, false); }
Imagem dilatacao(const Imagem &f, int r) { return morfo(f, r, true); }
Imagem abertura(const Imagem &f, int r) { return dilatacao(erosao(f, r), r); }
Imagem fechamento(const Imagem &f, int r) { return erosao(dilatacao(f, r), r); }

int contaBrancos(const Imagem &f) { int c = 0; for (double v : f.p) c += v > 0; return c; }

int main()
{
  Imagem im(200, 200);
  mt19937 rng(9);
  uniform_int_distribution<int> U(0, 199);
  for (int y = 40; y < 160; y++)
    for (int x = 30; x < 170; x++) im(x, y) = 255;                     // retangulo branco
  for (int k = 0; k < 300; k++) im(U(rng), U(rng)) = 255;               // pontos brancos soltos
  for (int k = 0; k < 300; k++) { int x = 30 + U(rng) % 140, y = 40 + U(rng) % 120; im(x, y) = 0; }  // furos
  for (int y = 40; y < 160; y++) im(100, y) = 0;                        // fresta de 1 pixel

  struct { const char *nome; Imagem r; } res[] = {
    {"original", im}, {"erosao", erosao(im, 2)}, {"dilatacao", dilatacao(im, 2)},
    {"abertura", abertura(im, 2)}, {"fechamento", fechamento(im, 2)},
    {"abertura_fechamento", fechamento(abertura(im, 2), 2)}};
  for (auto &r : res) {
    printf("%-20s %6d pixels brancos\n", r.nome, contaBrancos(r.r));
    salvaPGM(r.r, string("morf_") + r.nome + ".pgm");
  }
  printf("O retangulo limpo teria %d pixels.\n", 140 * 120);
  return 0;
}
