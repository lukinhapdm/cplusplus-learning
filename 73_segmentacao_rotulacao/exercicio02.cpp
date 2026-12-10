/*
Exercicio 2. Segmentacao por agrupamento: k-means nas intensidades.
1. escolhe K centros iniciais (espalhados entre o minimo e o maximo);
2. atribui cada pixel ao centro mais proximo;
3. recalcula cada centro como a media dos seus pixels;
4. repete 2-3 ate os centros pararem de mudar.
Generaliza o limiar para K classes (K = 2 se parece com Otsu). Segmenta a cena de teste em K = 2, 3 e 4 classes,
pintando cada pixel com o valor do seu centro.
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
  mt19937 rng(6);
  normal_distribution<double> ruido(0, 10);
  for (double &v : im.p) v += ruido(rng);
  double mn = *min_element(im.p.begin(), im.p.end()), mx = *max_element(im.p.begin(), im.p.end());
  for (int K : {2, 3, 4}) {
    vector<double> c(K);
    for (int k = 0; k < K; k++) c[k] = mn + (mx - mn) * (k + 0.5) / K;
    vector<int> rot(im.p.size());
    int it = 0;
    for (bool mudou = true; mudou && it < 100; it++) {
      for (size_t i = 0; i < im.p.size(); i++) {
        int melhor = 0;
        for (int k = 1; k < K; k++) if (fabs(im.p[i] - c[k]) < fabs(im.p[i] - c[melhor])) melhor = k;
        rot[i] = melhor;
      }
      vector<double> soma(K, 0), n(K, 0);
      for (size_t i = 0; i < im.p.size(); i++) { soma[rot[i]] += im.p[i]; n[rot[i]]++; }
      mudou = false;
      for (int k = 0; k < K; k++) {
        double novo = n[k] ? soma[k] / n[k] : c[k];
        if (fabs(novo - c[k]) > 0.01) mudou = true;
        c[k] = novo;
      }
    }
    printf("K = %d (%2d iteracoes): centros", K, it);
    for (double v : c) printf(" %6.1f", v);
    printf("\n");
    Imagem seg(im.w, im.h);
    for (size_t i = 0; i < im.p.size(); i++) seg.p[i] = c[rot[i]];
    salvaPGM(seg, "kmeans_K" + to_string(K) + ".pgm");
  }
  return 0;
}
