/*
Exemplo 1. Transformada Discreta de Fourier (DFT) 1D.
Todo sinal discreto de N amostras e uma soma de senoides; a DFT encontra a amplitude e a fase de cada uma:
    F(u) = soma_{x=0}^{N-1} f(x) e^{-j 2 pi u x / N},     f(x) = (1/N) soma_u F(u) e^{j 2 pi u x / N}
- |F(u)| e o espectro de amplitude: indica "quanto" da frequencia u existe no sinal.
- F(0) = soma das amostras (componente DC, ligada a media).
- Para sinal real, |F(u)| = |F(N - u)| (espectro simetrico).
- DFT direta custa O(N^2); a FFT calcula o mesmo em O(N log N).
Sinal: 2 + 3 cos(2 pi 5 x / N) + 1.5 sin(2 pi 12 x / N). O espectro deve ter picos so em u = 0, 5 e 12.
*/
#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <cstdio>
using namespace std;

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

vector<cd> dft(const vector<cd> &f)
{
  int N = f.size();
  vector<cd> F(N);
  for (int u = 0; u < N; u++)
    for (int x = 0; x < N; x++) F[u] += f[x] * polar(1.0, -2 * PI * u * x / N);
  return F;
}

int main()
{
  const int N = 64;
  vector<cd> f(N);
  for (int x = 0; x < N; x++) f[x] = 2 + 3 * cos(2 * PI * 5 * x / N) + 1.5 * sin(2 * PI * 12 * x / N);
  vector<cd> F = dft(f), G = f;
  fft(G, false);
  double difFFT = 0;
  for (int u = 0; u < N; u++) difFFT = max(difFFT, abs(F[u] - G[u]));
  printf("Maior diferenca entre DFT direta e FFT: %.2e\n\n", difFFT);
  printf("  u   |F(u)|   amplitude = |F(u)| / N (x2 se u != 0)\n");
  for (int u = 0; u <= N / 2; u++)
    if (abs(F[u]) > 1e-6) printf("%3d  %7.2f  %.2f\n", u, abs(F[u]), abs(F[u]) / N * (u ? 2 : 1));
  fft(G, true);
  double difInv = 0;
  for (int x = 0; x < N; x++) difInv = max(difInv, abs(G[x] - f[x]));
  printf("\nReconstrucao pela inversa: erro maximo %.2e\n", difInv);
  return 0;
}
