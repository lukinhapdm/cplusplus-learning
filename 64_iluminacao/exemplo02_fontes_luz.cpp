/*
Exemplo 2. Tipos de fontes de luz e atenuacao.
- Direcional: luz muito distante (sol); L e constante em toda a cena, sem atenuacao.
- Pontual: emite em todas as direcoes a partir de um ponto; L = normaliza(posLuz - p).
  Atenuacao com a distancia d: f(d) = 1 / (kc + kl d + kq d^2).
- Spot (holofote): pontual restrita a um cone de abertura theta; intensidade (-L . D)^e dentro do cone.
Ilumina um plano (chao) visto de cima com cada tipo de luz e imprime a intensidade difusa ao longo de uma linha.
Tambem salva luzes.pgm com os tres casos lado a lado.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace std;

struct V { double x, y, z; };
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { double l = sqrt(dot(a, a)); return {a.x / l, a.y / l, a.z / l}; }

const double PI = acos(-1.0);

double intensidade(int tipo, V p)          // p esta no chao (y = 0), normal (0, 1, 0)
{
  V Nn = {0, 1, 0};
  if (tipo == 0) return max(0.0, dot(Nn, norm({1, 2, 0.5})));          // direcional
  V pos = {0, 2, 0};
  V L = norm(pos - p);
  double d = sqrt(dot(pos - p, pos - p));
  double att = 1 / (1 + 0.2 * d + 0.1 * d * d);
  double dif = max(0.0, dot(Nn, L)) * att * 2.5;
  if (tipo == 1) return dif;                                            // pontual
  V D = {0, -1, 0};                                                     // spot apontado para baixo
  double c = dot({-L.x, -L.y, -L.z}, D);
  if (c < cos(30 * PI / 180)) return 0;                                 // fora do cone de 30 graus
  return dif * pow(c, 8);
}

int main()
{
  printf("   x   direcional  pontual   spot\n");
  for (double x = 0; x <= 4; x += 0.5)
    printf("%4.1f   %8.3f  %7.3f  %6.3f\n", x, intensidade(0, {x, 0, 0}), intensidade(1, {x, 0, 0}), intensidade(2, {x, 0, 0}));

  const int S = 200;
  vector<unsigned char> img(3 * S * S);
  for (int t = 0; t < 3; t++)
    for (int y = 0; y < S; y++)
      for (int x = 0; x < S; x++) {
        V p = {8.0 * x / S - 4, 0, 8.0 * y / S - 4};
        img[y * 3 * S + t * S + x] = lround(min(1.0, intensidade(t, p)) * 255);
      }
  ofstream f("luzes.pgm", ios::binary);
  f << "P5\n" << 3 * S << " " << S << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo luzes.pgm (direcional | pontual | spot)" << endl;
  return 0;
}
