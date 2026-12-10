/*
Exemplo 1. Operacoes aritmeticas e logicas entre imagens (pixel a pixel).
- Soma / media: a media de N imagens com ruido aleatorio independente reduz o desvio do ruido por sqrt(N).
- Subtracao: |A - B| destaca o que mudou entre duas imagens (deteccao de movimento, angiografia).
- Multiplicacao por mascara binaria: mantem a regiao de interesse e zera o resto.
- Combinacao linear (blend): C = alfa * A + (1 - alfa) * B.
- Resultados fora de [0, 255] precisam ser saturados (clamp) ou reescalados.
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

double desvio(const Imagem &a, const Imagem &b)        // raiz do erro quadratico medio
{
  double s = 0;
  for (size_t i = 0; i < a.p.size(); i++) s += (a.p[i] - b.p[i]) * (a.p[i] - b.p[i]);
  return sqrt(s / a.p.size());
}

int main()
{
  Imagem limpa = cenaTeste();
  mt19937 rng(1);
  normal_distribution<double> ruido(0, 30);

  for (int N : {1, 4, 16}) {
    Imagem media(limpa.w, limpa.h);
    for (int k = 0; k < N; k++)
      for (size_t i = 0; i < media.p.size(); i++) media.p[i] += (limpa.p[i] + ruido(rng)) / N;
    printf("Media de %2d imagens ruidosas: desvio do ruido = %.2f\n", N, desvio(media, limpa));
    salvaPGM(media, "media_" + to_string(N) + ".pgm");
  }

  Imagem mudou = limpa, dif(limpa.w, limpa.h), masc(limpa.w, limpa.h), blend(limpa.w, limpa.h);
  for (int y = 20; y < 60; y++)
    for (int x = 180; x < 240; x++) mudou(x, y) = 255;          // objeto novo na cena
  for (int y = 0; y < limpa.h; y++)
    for (int x = 0; x < limpa.w; x++) {
      dif(x, y) = fabs(mudou(x, y) - limpa(x, y));
      bool dentro = (x - 128) * (x - 128) + (y - 128) * (y - 128) < 90 * 90;
      masc(x, y) = limpa(x, y) * dentro;
      blend(x, y) = 0.5 * limpa(x, y) + 0.5 * (255.0 * x / limpa.w);
    }
  salvaPGM(dif, "subtracao.pgm");
  salvaPGM(masc, "mascara.pgm");
  salvaPGM(blend, "blend.pgm");
  return 0;
}
