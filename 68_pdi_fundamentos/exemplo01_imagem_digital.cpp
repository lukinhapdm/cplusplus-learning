/*
Exemplo 1. Imagem digital e formato PGM.
- Imagem digital: funcao f(x, y) amostrada em uma grade (pixels) e quantizada em niveis de cinza
  (8 bits -> 256 niveis, 0 = preto, 255 = branco). Imagem colorida: tres canais (R, G, B).
- PGM (P5): cabecalho em texto "P5 largura altura maximo" seguido dos bytes dos pixels.
  E o formato mais simples para estudar PDI (abre no GIMP, IrfanView, visualizadores do VS Code etc.).
- Estatisticas basicas: minimo, maximo, media (brilho) e desvio padrao (contraste) e o histograma
  (quantos pixels tem cada nivel de cinza).
Gera uma cena de teste, salva, le de volta e calcula as estatisticas.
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

Imagem lerPGM(const string &nome)
{
  ifstream f(nome, ios::binary);
  string tipo; int w, h, maximo;
  f >> tipo >> w >> h >> maximo;
  f.get();                                        // um caractere em branco separa cabecalho e dados
  Imagem im(w, h);
  for (double &v : im.p) v = (unsigned char)f.get();
  return im;
}

int main()
{
  salvaPGM(cenaTeste(), "cena.pgm");
  Imagem im = lerPGM("cena.pgm");
  cout << "Tamanho: " << im.w << " x " << im.h << " = " << im.p.size() << " pixels" << endl;

  double mn = 255, mx = 0, soma = 0, soma2 = 0;
  vector<int> hist(256, 0);
  for (double v : im.p) { mn = min(mn, v); mx = max(mx, v); soma += v; soma2 += v * v; hist[(int)v]++; }
  double media = soma / im.p.size(), desvio = sqrt(soma2 / im.p.size() - media * media);
  printf("Min %.0f  Max %.0f  Media %.1f  Desvio padrao %.1f\n", mn, mx, media, desvio);

  cout << "Histograma (16 faixas de 16 niveis):" << endl;
  for (int b = 0; b < 16; b++) {
    int c = 0;
    for (int k = 0; k < 16; k++) c += hist[b * 16 + k];
    printf("%3d-%3d %6d %s\n", b * 16, b * 16 + 15, c, string(c / 600, '*').c_str());
  }
  return 0;
}
