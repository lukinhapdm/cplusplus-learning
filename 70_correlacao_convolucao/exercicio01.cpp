/*
Exercicio 1. Casamento de padroes (template matching) por correlacao cruzada normalizada (NCC).
Para cada posicao (x, y), compara o padrao t com a janela w da imagem do mesmo tamanho:
    NCC = soma (w - media_w)(t - media_t) / sqrt(soma (w - media_w)^2 * soma (t - media_t)^2)
NCC esta em [-1, 1] e nao depende de brilho/contraste (diferente da correlacao simples, que favorece
regioes claras). O maximo indica onde o padrao esta.
Recorta um padrao da cena, escurece/contrasta a cena e localiza o padrao. Saida: mapa_ncc.pgm.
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

int main()
{
  Imagem cena = cenaTeste();
  const int TX = 116, TY = 20, TW = 24, TH = 24;           // padrao: canto superior direito do retangulo
  Imagem t(TW, TH);
  for (int y = 0; y < TH; y++)
    for (int x = 0; x < TW; x++) t(x, y) = cena(TX + x, TY + y);
  for (double &v : cena.p) v = 0.6 * v + 20;               // muda brilho e contraste da cena

  double mt = 0;
  for (double v : t.p) mt += v;
  mt /= t.p.size();
  Imagem mapa(cena.w - TW + 1, cena.h - TH + 1);
  double melhor = -2; int bx = 0, by = 0;
  for (int y = 0; y < mapa.h; y++)
    for (int x = 0; x < mapa.w; x++) {
      double mw = 0;
      for (int j = 0; j < TH; j++) for (int i = 0; i < TW; i++) mw += cena(x + i, y + j);
      mw /= TW * TH;
      double num = 0, dw = 0, dt = 0;
      for (int j = 0; j < TH; j++)
        for (int i = 0; i < TW; i++) {
          double a = cena(x + i, y + j) - mw, b = t(i, j) - mt;
          num += a * b; dw += a * a; dt += b * b;
        }
      double ncc = (dw > 0 && dt > 0) ? num / sqrt(dw * dt) : 0;
      mapa(x, y) = (ncc + 1) * 127.5;
      if (ncc > melhor) { melhor = ncc; bx = x; by = y; }
    }
  printf("Padrao retirado de (%d, %d); encontrado em (%d, %d) com NCC = %.3f\n", TX, TY, bx, by, melhor);
  salvaPGM(mapa, "mapa_ncc.pgm");
  return 0;
}
