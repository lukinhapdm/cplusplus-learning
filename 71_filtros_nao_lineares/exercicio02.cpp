/*
Exercicio 2. Morfologia em tons de cinza: gradiente morfologico e top-hat.
- Gradiente morfologico = dilatacao - erosao: realca bordas (alternativa nao linear ao Sobel).
- Top-hat (branco) = f - abertura(f): extrai detalhes claros menores que o elemento estruturante,
  mesmo sobre um fundo com iluminacao nao uniforme (o fundo e removido pela abertura).
Cena: pequenos pontos claros sobre um fundo com gradiente forte; o top-hat seguido de limiar
encontra os pontos, enquanto um limiar direto na imagem falha.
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

Imagem morfo(const Imagem &f, int r, bool dilata)
{
  Imagem g(f.w, f.h);
  for (int y = 0; y < f.h; y++)
    for (int x = 0; x < f.w; x++) {
      double v = dilata ? -1e9 : 1e9;
      for (int j = -r; j <= r; j++)
        for (int i = -r; i <= r; i++) {
          double p = f.get(x + i, y + j);
          v = dilata ? max(v, p) : min(v, p);
        }
      g(x, y) = v;
    }
  return g;
}

int main()
{
  const int S = 256;
  Imagem f(S, S);
  int pontos = 0;
  for (int y = 0; y < S; y++)
    for (int x = 0; x < S; x++) f(x, y) = 20 + 180.0 * x / S;              // iluminacao nao uniforme
  for (int cy = 16; cy < S; cy += 32)
    for (int cx = 16; cx < S; cx += 32, pontos++)
      for (int j = -2; j <= 2; j++)
        for (int i = -2; i <= 2; i++) f(cx + i, cy + j) += 40;           // pontos 5x5, 40 niveis acima do fundo

  Imagem dil = morfo(f, 1, true), ero = morfo(f, 1, false), grad(S, S);
  for (int i = 0; i < S * S; i++) grad.p[i] = dil.p[i] - ero.p[i];
  Imagem aber = morfo(morfo(f, 4, false), 4, true), top(S, S), limDireto(S, S), limTop(S, S);
  int acertosDireto = 0, acertosTop = 0;
  for (int i = 0; i < S * S; i++) {
    top.p[i] = f.p[i] - aber.p[i];
    limDireto.p[i] = f.p[i] > 150 ? 255 : 0;
    limTop.p[i] = top.p[i] > 20 ? 255 : 0;
  }
  for (int cy = 16; cy < S; cy += 32)
    for (int cx = 16; cx < S; cx += 32) {
      // um ponto e "detectado" se o centro passa no limiar e o fundo ao lado nao
      acertosDireto += limDireto(cx, cy) > 0 && limDireto(cx + 8, cy) == 0;
      acertosTop += limTop(cx, cy) > 0 && limTop(cx + 8, cy) == 0;
    }
  printf("Pontos na imagem: %d\nDetectados com limiar direto: %d\nDetectados com top-hat + limiar: %d\n", pontos, acertosDireto, acertosTop);
  salvaPGM(f, "entrada.pgm");
  salvaPGM(grad, "gradiente_morfologico.pgm");
  salvaPGM(top, "top_hat.pgm");
  salvaPGM(limDireto, "limiar_direto.pgm");
  salvaPGM(limTop, "limiar_top_hat.pgm");
  return 0;
}
