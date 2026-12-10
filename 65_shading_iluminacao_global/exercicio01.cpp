/*
Exercicio 1. Sombras duras x sombras suaves (luz de area com Monte Carlo).
- Luz pontual: o ponto esta ou nao esta na sombra -> borda da sombra abrupta.
- Luz de area (quadrado de lado 2): lanca K raios de sombra para pontos aleatorios da luz e usa a fracao
  visivel; surge a penumbra (sombra parcial). Mais amostras -> menos ruido.
Cena: esfera sobre um chao, vista de cima. Gera sombra_K1.pgm (pontual), sombra_K16.pgm e sombra_K64.pgm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <random>
#include <string>
using namespace std;

struct V { double x, y, z; };
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

const V centro = {0, 1, 0};                     // esfera de raio 1 apoiada no chao y = 0
bool bloqueia(V p, V q)                         // o segmento p -> q cruza a esfera?
{
  V d = q - p, oc = p - centro;
  double a = dot(d, d), b = dot(oc, d), c = dot(oc, oc) - 1, disc = b * b - a * c;
  if (disc < 0) return false;
  double t = (-b - sqrt(disc)) / a;
  return t > 0 && t < 1;
}

int main()
{
  const int S = 200;
  mt19937 rng(42);
  uniform_real_distribution<double> U(-1, 1);
  for (int K : {1, 16, 64}) {
    vector<unsigned char> img(S * S);
    for (int y = 0; y < S; y++)
      for (int x = 0; x < S; x++) {
        V p = {8.0 * x / S - 3, 0, 8.0 * y / S - 4};          // ponto do chao
        int visiveis = 0;
        for (int k = 0; k < K; k++) {
          V l = {-1, 5, -1};                                    // centro da luz
          if (K > 1) { l.x += U(rng); l.z += U(rng); }          // ponto aleatorio na luz de area
          if (!bloqueia(p, l)) visiveis++;
        }
        img[y * S + x] = 40 + 200 * visiveis / K;
      }
    string nome = "sombra_K" + to_string(K) + ".pgm";
    ofstream f(nome, ios::binary);
    f << "P5\n" << S << " " << S << "\n255\n";
    f.write((char *)img.data(), img.size());
    cout << "Salvo " << nome << endl;
  }
  return 0;
}
