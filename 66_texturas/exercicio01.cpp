/*
Exercicio 1. Texturas procedurais com ruido.
Em vez de uma imagem, a textura e uma funcao f(u, v). Implementar value noise (valores aleatorios em uma
grade interpolados suavemente com a curva s(t) = 3t^2 - 2t^3) e combinar oitavas (turbulencia/fBm):
    fbm(p) = soma_k 0.5^k * ruido(2^k p)
Gerar duas texturas: nuvens (fbm direto) e madeira (aneis: frac(10 * raio + 3 * fbm)). Saidas: nuvens.pgm e madeira.ppm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

double hash2(int x, int y)                   // valor pseudoaleatorio deterministico em [0, 1]
{
  unsigned h = x * 374761393u + y * 668265263u;
  h = (h ^ (h >> 13)) * 1274126177u;
  return (h ^ (h >> 16)) / 4294967295.0;
}

double ruido(double x, double y)
{
  int i = floor(x), j = floor(y);
  double fx = x - i, fy = y - j;
  double sx = fx * fx * (3 - 2 * fx), sy = fy * fy * (3 - 2 * fy);
  double a = hash2(i, j), b = hash2(i + 1, j), c = hash2(i, j + 1), d = hash2(i + 1, j + 1);
  return (a * (1 - sx) + b * sx) * (1 - sy) + (c * (1 - sx) + d * sx) * sy;
}

double fbm(double x, double y)
{
  double s = 0, amp = 0.5;
  for (int k = 0; k < 6; k++) { s += amp * ruido(x, y); x *= 2; y *= 2; amp *= 0.5; }
  return s / (1 - 1.0 / 64);                 // normaliza para ~[0, 1]
}

int main()
{
  const int S = 256;
  vector<unsigned char> nuvens(S * S), madeira(S * S * 3);
  for (int y = 0; y < S; y++)
    for (int x = 0; x < S; x++) {
      double u = 4.0 * x / S, v = 4.0 * y / S;
      nuvens[y * S + x] = lround(fbm(u, v) * 255);
      double dx = x - S / 2.0, dy = y - S / 2.0, raio = sqrt(dx * dx + dy * dy) / S;
      double anel = 10 * raio + 3 * fbm(u, v);
      double t = anel - floor(anel);         // parte fracionaria -> aneis
      unsigned char *p = &madeira[(y * S + x) * 3];
      p[0] = lround(120 + 90 * t); p[1] = lround(70 + 50 * t); p[2] = lround(30 + 20 * t);
    }
  ofstream f1("nuvens.pgm", ios::binary);
  f1 << "P5\n" << S << " " << S << "\n255\n";
  f1.write((char *)nuvens.data(), nuvens.size());
  ofstream f2("madeira.ppm", ios::binary);
  f2 << "P6\n" << S << " " << S << "\n255\n";
  f2.write((char *)madeira.data(), madeira.size());
  cout << "Salvo nuvens.pgm e madeira.ppm" << endl;
  return 0;
}
