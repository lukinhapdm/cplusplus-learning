/*
Exercicio 2. Modos de repeticao (wrap) de textura.
Quando (u, v) sai de [0, 1], o modo de wrap define o texel usado:
- repeat:         u - floor(u)                      (GL_REPEAT)
- mirrored repeat: espelha a cada repeticao         (GL_MIRRORED_REPEAT)
- clamp to edge:  limita a [0, 1] (repete a borda)  (GL_CLAMP_TO_EDGE)
Aplicar uma textura em gradiente com uma seta em um quadrado com u, v em [-1, 2] e salvar os tres modos
lado a lado em wrap.pgm. Imprimir tambem o mapeamento de alguns valores de u.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace std;

double repeat(double u) { return u - floor(u); }
double mirrored(double u) { double r = repeat(u); return (int(floor(u)) & 1) ? 1 - r : r; }
double clampe(double u) { return min(1.0, max(0.0, u)); }

double textura(double u, double v)          // gradiente horizontal com um triangulo (seta) escuro
{
  bool seta = u > 0.2 && u < 0.8 && fabs(v - 0.5) < 0.3 * (0.8 - u) / 0.6;
  return seta ? 0.05 : 0.3 + 0.6 * u;
}

int main()
{
  double (*modos[3])(double) = {repeat, mirrored, clampe};
  printf("   u    repeat  mirrored  clamp\n");
  for (double u = -1; u <= 2.01; u += 0.5) printf("%5.1f  %6.2f  %8.2f  %5.2f\n", u, repeat(u), mirrored(u), clampe(u));

  const int S = 180;
  vector<unsigned char> img(3 * S * S);
  for (int m = 0; m < 3; m++)
    for (int y = 0; y < S; y++)
      for (int x = 0; x < S; x++) {
        double u = -1 + 3.0 * x / S, v = -1 + 3.0 * y / S;
        img[y * 3 * S + m * S + x] = lround(textura(modos[m](u), modos[m](v)) * 255);
      }
  ofstream f("wrap.pgm", ios::binary);
  f << "P5\n" << 3 * S << " " << S << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo wrap.pgm (repeat | mirrored | clamp)" << endl;
  return 0;
}
