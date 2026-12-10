/*
Exercicio 2. Teorema da convolucao.
    f * h  (convolucao no espaco)   <->   F . H  (produto ponto a ponto na frequencia)
Com a DFT a convolucao e CIRCULAR (a imagem se repete periodicamente). Verificar numericamente que
a convolucao circular direta de uma imagem 64x64 com uma mascara 7x7 e igual a IFFT(FFT(f) . FFT(h)),
e comparar o numero de operacoes: direto ~ N^2 K^2, pela FFT ~ 3 N^2 log2(N^2) + N^2.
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
  const int N = 64, K = 7, R = K / 2;
  Imagem f = cenaTeste(N, N);
  mt19937 rng(2);
  uniform_real_distribution<double> U(-1, 1);
  vector<vector<double>> h(K, vector<double>(K));
  for (auto &l : h) for (double &v : l) v = U(rng);              // mascara qualquer (nao simetrica)

  Imagem direta(N, N);
  for (int y = 0; y < N; y++)
    for (int x = 0; x < N; x++) {
      double s = 0;
      for (int j = -R; j <= R; j++)
        for (int i = -R; i <= R; i++) s += h[j + R][i + R] * f(((x - i) % N + N) % N, ((y - j) % N + N) % N);
      direta(x, y) = s;
    }

  vector<cd> F(f.p.begin(), f.p.end()), H(N * N, 0);
  for (int j = -R; j <= R; j++)
    for (int i = -R; i <= R; i++) H[((j + N) % N) * N + (i + N) % N] = h[j + R][i + R];   // mascara centrada na origem
  fft2(F, N, false);
  fft2(H, N, false);
  for (int i = 0; i < N * N; i++) F[i] *= H[i];
  fft2(F, N, true);

  double erro = 0;
  for (int i = 0; i < N * N; i++) erro = max(erro, fabs(F[i].real() - direta.p[i]));
  printf("Maior diferenca entre os dois metodos: %.2e\n", erro);
  for (int n : {64, 512, 2048}) {
    double dir = 1.0 * n * n * K * K, viaFFT = 3.0 * n * n * log2(1.0 * n * n) + 1.0 * n * n;
    printf("N = %4d, mascara %dx%d: direto %.2e  FFT %.2e\n", n, K, K, dir, viaFFT);
  }
  printf("(com mascaras grandes, ex. 31x31, a FFT vence com folga)\n");
  return 0;
}
