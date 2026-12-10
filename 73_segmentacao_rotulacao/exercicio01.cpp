/*
Exercicio 1. Segmentacao por crescimento de regioes (region growing).
A partir de uma semente, agrega vizinhos (conectividade-4) cuja intensidade difere da media atual da
regiao em no maximo um limiar. Diferente do limiar global, considera a vizinhanca: so pega o objeto
conectado a semente, mesmo que outro objeto tenha a mesma intensidade.
Implementado com uma fila (busca em largura). Segmenta o disco escuro da cena de teste.
*/
#include <queue>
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

Imagem cresce(const Imagem &im, int sx, int sy, double limiar, int &tamanho)
{
  Imagem reg(im.w, im.h, 0);
  queue<pair<int, int>> fila;
  fila.push({sx, sy});
  reg(sx, sy) = 255;
  double soma = im.get(sx, sy);
  tamanho = 1;
  int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
  while (!fila.empty()) {
    auto [x, y] = fila.front(); fila.pop();
    for (int k = 0; k < 4; k++) {
      int nx = x + dx[k], ny = y + dy[k];
      if (nx < 0 || ny < 0 || nx >= im.w || ny >= im.h || reg(nx, ny)) continue;
      if (fabs(im.get(nx, ny) - soma / tamanho) > limiar) continue;
      reg(nx, ny) = 255;
      soma += im.get(nx, ny);
      tamanho++;
      fila.push({nx, ny});
    }
  }
  return reg;
}

int main()
{
  Imagem im = cenaTeste();
  mt19937 rng(8);
  normal_distribution<double> ruido(0, 6);
  for (double &v : im.p) v += ruido(rng);
  for (int lim : {5, 25, 80}) {
    int tam;
    Imagem r = cresce(im, 174, 169, lim, tam);              // semente no centro do disco
    printf("Limiar %2d: regiao com %5d pixels\n", lim, tam);
    salvaPGM(r, "regiao_limiar" + to_string(lim) + ".pgm");
  }
  printf("Area do disco: ~%.0f pixels (limiar pequeno demais para cedo; grande demais vaza para o fundo)\n", acos(-1.0) * 51.2 * 51.2);
  return 0;
}
