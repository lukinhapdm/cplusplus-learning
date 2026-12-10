/*
Exemplo 2. Amostragem e quantizacao.
- Amostragem (resolucao espacial): quantos pixels representam a cena. Reduzir pela metade descarta
  detalhes; ao reampliar (replicando pixels) aparece o efeito "quadriculado" (pixelizacao).
- Quantizacao (resolucao de intensidade): quantos niveis de cinza. Com poucos bits surgem
  falsos contornos nas regioes de variacao suave (veja o gradiente do fundo).
  Nivel quantizado com k bits: q = floor(v / 2^(8-k)) * 2^(8-k) + metade do passo.
Gera amostragem_N.pgm (N = 1, 4, 16) e quantizacao_Kbits.pgm (K = 1, 2, 4).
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
  Imagem im = cenaTeste();
  for (int fator : {1, 4, 16}) {                  // mantem um pixel a cada 'fator' e replica
    Imagem r(im.w, im.h);
    for (int y = 0; y < im.h; y++)
      for (int x = 0; x < im.w; x++) r(x, y) = im.get(x / fator * fator, y / fator * fator);
    salvaPGM(r, "amostragem_" + to_string(fator) + ".pgm");
  }
  for (int bits : {1, 2, 4}) {
    int passo = 1 << (8 - bits);
    Imagem q(im.w, im.h);
    for (size_t i = 0; i < im.p.size(); i++) q.p[i] = int(im.p[i]) / passo * passo + passo / 2;
    salvaPGM(q, "quantizacao_" + to_string(bits) + "bits.pgm");
    printf("  %d bits -> %d niveis de cinza\n", bits, 1 << bits);
  }
  return 0;
}
