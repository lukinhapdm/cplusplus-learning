/*
Exemplo 1. Modelo de iluminacao local de Phong.
I = ka * Ia  +  kd * Il * max(0, N.L)  +  ks * Il * max(0, R.V)^n
- Ambiente (ka): luz espalhada pelo ambiente, igual em todo ponto (evita sombra totalmente preta).
- Difusa / Lambert (kd): depende do angulo entre a normal N e a direcao da luz L; igual de qualquer ponto de vista.
- Especular (ks, n): brilho concentrado em torno da direcao de reflexao R = 2 (N.L) N - L;
  depende do observador V. Quanto maior o expoente n, menor e mais intenso o brilho.
Desenha uma esfera iluminada (lancando um raio por pixel) e salva as parcelas separadas e a soma.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <string>
#include <algorithm>
using namespace std;

struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(double k, V a) { return {k * a.x, k * a.y, k * a.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { return (1 / sqrt(dot(a, a))) * a; }

int main()
{
  const int N = 256;
  const double ka = 0.15, kd = 0.6, ks = 0.5, n = 40;
  V luz = {3, 3, 4}, olho = {0, 0, 5};
  const char *nomes[4] = {"ambiente.pgm", "difusa.pgm", "especular.pgm", "phong.pgm"};
  vector<vector<unsigned char>> imgs(4, vector<unsigned char>(N * N, 0));

  for (int py = 0; py < N; py++)
    for (int px = 0; px < N; px++) {
      // raio do olho passando pelo pixel (plano z = 0, janela [-1.5, 1.5]^2)
      V alvo = {3.0 * px / N - 1.5, 1.5 - 3.0 * py / N, 0};
      V d = norm(alvo - olho);
      // intersecao com a esfera unitaria na origem: |o + t d|^2 = 1
      double b = dot(olho, d), c = dot(olho, olho) - 1, disc = b * b - c;
      if (disc < 0) continue;
      double t = -b - sqrt(disc);
      V p = olho + t * d, Nn = norm(p), L = norm(luz - p), Vv = norm(olho - p);
      double nl = max(0.0, dot(Nn, L));
      V R = 2 * dot(Nn, L) * Nn - L;
      double rv = nl > 0 ? max(0.0, dot(R, Vv)) : 0;
      double parc[4] = {ka, kd * nl, ks * pow(rv, n), 0};
      parc[3] = parc[0] + parc[1] + parc[2];
      for (int k = 0; k < 4; k++) imgs[k][py * N + px] = lround(min(1.0, parc[k]) * 255);
    }
  for (int k = 0; k < 4; k++) {
    ofstream f(nomes[k], ios::binary);
    f << "P5\n" << N << " " << N << "\n255\n";
    f.write((char *)imgs[k].data(), imgs[k].size());
    cout << "Salvo " << nomes[k] << endl;
  }
  return 0;
}
