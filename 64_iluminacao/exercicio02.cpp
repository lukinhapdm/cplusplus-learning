/*
Exercicio 2. Esfera colorida com varias luzes coloridas.
Para cada luz i: I += Ili * (kd * cor * max(0, N.Li) + ks * max(0, N.Hi)^n), usando Blinn-Phong.
Luzes: vermelha a esquerda, verde em cima e azul a direita; o material e branco.
Onde as luzes se sobrepoem as cores se somam (vermelho + verde = amarelo etc.). Saida: esfera_luzes.ppm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(double k, V a) { return {k * a.x, k * a.y, k * a.z}; }
V mul(V a, V b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { return (1 / sqrt(dot(a, a))) * a; }

int main()
{
  const int N = 300;
  V olho = {0, 0, 5}, cor = {1, 1, 1};
  V pos[3] = {{-4, 0, 3}, {0, 4, 3}, {4, 0, 3}}, Il[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
  vector<unsigned char> img(N * N * 3, 20);
  for (int py = 0; py < N; py++)
    for (int px = 0; px < N; px++) {
      V d = norm(V{3.0 * px / N - 1.5, 1.5 - 3.0 * py / N, 0} - olho);
      double b = dot(olho, d), disc = b * b - (dot(olho, olho) - 1);
      if (disc < 0) continue;
      V p = olho + (-b - sqrt(disc)) * d, Nn = norm(p), Vv = norm(olho - p);
      V I = 0.05 * cor;                                           // ambiente
      for (int i = 0; i < 3; i++) {
        V L = norm(pos[i] - p), H = norm(L + Vv);
        double nl = max(0.0, dot(Nn, L));
        double esp = nl > 0 ? pow(max(0.0, dot(Nn, H)), 120) : 0;
        I = I + mul(Il[i], 0.8 * nl * cor + V{esp, esp, esp});
      }
      unsigned char *q = &img[(py * N + px) * 3];
      q[0] = lround(min(1.0, I.x) * 255); q[1] = lround(min(1.0, I.y) * 255); q[2] = lround(min(1.0, I.z) * 255);
    }
  ofstream f("esfera_luzes.ppm", ios::binary);
  f << "P6\n" << N << " " << N << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo esfera_luzes.ppm" << endl;
  return 0;
}
