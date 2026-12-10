/*
Exercicio 2. Descritores de textura com a matriz de co-ocorrencia (GLCM, Haralick).
P(i, j) = probabilidade de um pixel com nivel i ter, a deslocamento (dx, dy), um vizinho com nivel j
(niveis reduzidos para 8 para a matriz ficar pequena). Descritores:
- contraste    = soma (i - j)^2 P(i, j)        -> alto para texturas com variacoes bruscas;
- energia      = soma P(i, j)^2                -> alta para texturas uniformes/regulares;
- homogeneidade = soma P(i, j) / (1 + |i - j|) -> alta quando vizinhos tem niveis parecidos;
- entropia     = -soma P log2 P                -> alta para texturas aleatorias.
Compara quatro texturas sinteticas: lisa, listras finas, xadrez grosso e ruido.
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

void glcm(const Imagem &im, int dx, int dy, double &cont, double &ener, double &homo, double &entr)
{
  const int L = 8;
  vector<vector<double>> P(L, vector<double>(L, 0));
  double n = 0;
  for (int y = 0; y < im.h - dy; y++)
    for (int x = 0; x < im.w - dx; x++) {
      int i = min(L - 1, (int)(im.get(x, y) / 256 * L)), j = min(L - 1, (int)(im.get(x + dx, y + dy) / 256 * L));
      P[i][j]++; P[j][i]++;                         // simetrica
      n += 2;
    }
  cont = ener = homo = entr = 0;
  for (int i = 0; i < L; i++)
    for (int j = 0; j < L; j++) {
      double p = P[i][j] / n;
      cont += (i - j) * (i - j) * p;
      ener += p * p;
      homo += p / (1 + abs(i - j));
      if (p > 0) entr -= p * log2(p);
    }
}

int main()
{
  const int S = 128;
  mt19937 rng(14);
  uniform_real_distribution<double> U(0, 255);
  normal_distribution<double> N(0, 8);
  Imagem tex[4] = {Imagem(S, S), Imagem(S, S), Imagem(S, S), Imagem(S, S)};
  for (int y = 0; y < S; y++)
    for (int x = 0; x < S; x++) {
      tex[0](x, y) = max(0.0, min(255.0, 120 + N(rng)));       // lisa (pouca variacao)
      tex[1](x, y) = (x / 2) % 2 ? 220 : 30;                     // listras verticais de 2 pixels
      tex[2](x, y) = ((x / 16) + (y / 16)) % 2 ? 220 : 30;       // xadrez de casas 16x16
      tex[3](x, y) = U(rng);                                     // ruido uniforme
    }
  const char *nomes[4] = {"lisa", "listras", "xadrez", "ruido"};
  printf("Deslocamento (1, 0) - vizinho a direita\n");
  printf("%-8s %9s %8s %13s %9s\n", "textura", "contraste", "energia", "homogeneidade", "entropia");
  for (int t = 0; t < 4; t++) {
    double c, e, h, en;
    glcm(tex[t], 1, 0, c, e, h, en);
    printf("%-8s %9.3f %8.3f %13.3f %9.3f\n", nomes[t], c, e, h, en);
    salvaPGM(tex[t], string("textura_") + nomes[t] + ".pgm");
  }
  return 0;
}
