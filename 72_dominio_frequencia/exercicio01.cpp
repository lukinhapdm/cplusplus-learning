/*
Exercicio 1. Filtros passa-alta e rejeita-faixa no dominio da frequencia.
- Butterworth passa-baixa de ordem n: H = 1 / (1 + (D / D0)^(2n)) -> transicao suave controlada por n.
- Passa-alta = 1 - passa-baixa: realca bordas e remove o fundo (componente DC zerada).
- Ruido periodico (listras) aparece como pares de picos isolados no espectro; um filtro que zera
  pequenas regioes em torno desses picos (notch / rejeita-faixa) o remove quase sem afetar o resto.
Gera passa_alta_butterworth.pgm, com_listras.pgm e listras_removidas.pgm (com RMSE antes e depois).
*/
#include <complex>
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

typedef complex<double> cd;
const double PI = acos(-1.0);

// FFT iterativa (Cooley-Tukey, raiz 2); n deve ser potencia de 2. inversa = true calcula a IFFT
void fft(vector<cd> &a, bool inversa)
{
  int n = a.size();
  for (int i = 1, j = 0; i < n; i++) {                 // reordena por inversao de bits
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) swap(a[i], a[j]);
  }
  for (int len = 2; len <= n; len <<= 1) {
    cd w(cos(2 * PI / len * (inversa ? 1 : -1)), sin(2 * PI / len * (inversa ? 1 : -1)));
    for (int i = 0; i < n; i += len) {
      cd wk = 1;
      for (int k = 0; k < len / 2; k++, wk *= w) {
        cd u = a[i + k], v = a[i + k + len / 2] * wk;   // "borboleta"
        a[i + k] = u + v; a[i + k + len / 2] = u - v;
      }
    }
  }
  if (inversa) for (cd &x : a) x /= n;
}

// FFT 2D separavel: FFT em todas as linhas e depois em todas as colunas
void fft2(vector<cd> &m, int n, bool inversa)
{
  vector<cd> t(n);
  for (int y = 0; y < n; y++) {
    for (int x = 0; x < n; x++) t[x] = m[y * n + x];
    fft(t, inversa);
    for (int x = 0; x < n; x++) m[y * n + x] = t[x];
  }
  for (int x = 0; x < n; x++) {
    for (int y = 0; y < n; y++) t[y] = m[y * n + x];
    fft(t, inversa);
    for (int y = 0; y < n; y++) m[y * n + x] = t[y];
  }
}

// distancia da frequencia (u, v) ao centro, considerando que as frequencias altas ficam no meio do vetor
double distFreq(int u, int v, int n)
{
  double du = u < n / 2 ? u : u - n, dv = v < n / 2 ? v : v - n;
  return sqrt(du * du + dv * dv);
}

int main()
{
  Imagem f = cenaTeste(256, 256);
  int n = f.w;

  vector<cd> m(f.p.begin(), f.p.end());
  fft2(m, n, false);
  for (int v = 0; v < n; v++)
    for (int u = 0; u < n; u++) {
      double D = distFreq(u, v, n), D0 = 15;
      m[v * n + u] *= 1 - 1 / (1 + pow(D / D0, 2 * 2));       // Butterworth ordem 2
    }
  fft2(m, n, true);
  Imagem pa(n, n);
  for (int i = 0; i < n * n; i++) pa.p[i] = 128 + 2 * m[i].real();
  salvaPGM(pa, "passa_alta_butterworth.pgm");

  // listras: cosseno com 32 ciclos na horizontal -> picos em (u, v) = (32, 0) e (n - 32, 0)
  Imagem l = f;
  for (int y = 0; y < n; y++)
    for (int x = 0; x < n; x++) l(x, y) += 40 * cos(2 * PI * 32 * x / n);
  vector<cd> L(l.p.begin(), l.p.end());
  fft2(L, n, false);
  for (int v = 0; v < n; v++)
    for (int u = 0; u < n; u++) {
      double du = u < n / 2 ? u : u - n, dv = v < n / 2 ? v : v - n;
      if (hypot(fabs(du) - 32, dv) < 3) L[v * n + u] = 0;      // notch em torno de (+-32, 0)
    }
  fft2(L, n, true);
  Imagem lr(n, n);
  double e1 = 0, e2 = 0;
  for (int i = 0; i < n * n; i++) {
    lr.p[i] = L[i].real();
    e1 += (l.p[i] - f.p[i]) * (l.p[i] - f.p[i]);
    e2 += (lr.p[i] - f.p[i]) * (lr.p[i] - f.p[i]);
  }
  printf("RMSE com listras: %.2f  depois do notch: %.2f\n", sqrt(e1 / (n * n)), sqrt(e2 / (n * n)));
  salvaPGM(l, "com_listras.pgm");
  salvaPGM(lr, "listras_removidas.pgm");
  return 0;
}
