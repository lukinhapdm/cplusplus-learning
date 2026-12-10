/*
Exemplo 2. Operacoes radiometricas (transformacoes de intensidade): s = T(r), aplicadas a cada pixel.
- Negativo:     s = 255 - r
- Logaritmo:    s = c * log(1 + r), c = 255 / log(256)  -> realca tons escuros (comprime os claros)
- Potencia/gama: s = 255 * (r / 255)^gama  -> gama < 1 clareia, gama > 1 escurece
- Alargamento de contraste (linear por partes): mapeia [r1, r2] para [0, 255] (saturando fora)
Como T depende so de r, pode ser pre-calculada numa tabela (LUT) de 256 posicoes.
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

Imagem aplicaLUT(const Imagem &im, const vector<double> &lut)
{
  Imagem r = im;
  for (double &v : r.p) v = lut[(int)lround(max(0.0, min(255.0, v)))];
  return r;
}

int main()
{
  Imagem im = cenaTeste();
  vector<double> neg(256), lg(256), g04(256), g25(256), cont(256);
  double c = 255 / log(256.0), r1 = 50, r2 = 130;
  for (int r = 0; r < 256; r++) {
    neg[r] = 255 - r;
    lg[r] = c * log(1.0 + r);
    g04[r] = 255 * pow(r / 255.0, 0.4);
    g25[r] = 255 * pow(r / 255.0, 2.5);
    cont[r] = max(0.0, min(255.0, (r - r1) * 255 / (r2 - r1)));
  }
  printf("   r  negativo   log  gama0.4  gama2.5  contraste\n");
  for (int r = 0; r < 256; r += 32) printf("%4d  %8.0f %5.0f  %7.0f  %7.0f  %9.0f\n", r, neg[r], lg[r], g04[r], g25[r], cont[r]);
  salvaPGM(aplicaLUT(im, neg), "negativo.pgm");
  salvaPGM(aplicaLUT(im, lg), "log.pgm");
  salvaPGM(aplicaLUT(im, g04), "gama_0.4.pgm");
  salvaPGM(aplicaLUT(im, g25), "gama_2.5.pgm");
  salvaPGM(aplicaLUT(im, cont), "contraste.pgm");
  return 0;
}
