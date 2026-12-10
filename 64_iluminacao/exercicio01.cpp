/*
Exercicio 1. Phong x Blinn-Phong.
Blinn-Phong troca R.V por N.H, com o vetor meio-caminho H = normaliza(L + V): mais barato e mais estavel
quando o angulo entre R e V passa de 90 graus. Para um brilho de tamanho parecido, usa-se n_blinn ~ 4 n_phong.
Para varios angulos do observador, comparar o termo especular dos dois modelos em um ponto com N = (0,1,0)
e luz a 45 graus.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace std;

struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator*(double k, V a) { return {k * a.x, k * a.y, k * a.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { return (1 / sqrt(dot(a, a))) * a; }

int main()
{
  const double PI = acos(-1.0), n = 20;
  V N = {0, 1, 0}, L = norm({-1, 1, 0});
  V R = 2 * dot(N, L) * N - L;                      // reflexao: (1, 1, 0) normalizado
  printf("angulo V  Phong(n=20)  Blinn(n=80)\n");
  for (int g = -90; g <= 90; g += 15) {
    double a = g * PI / 180;
    V Vv = {sin(a), cos(a), 0};                     // observador girando no plano xy
    V H = norm(L + Vv);
    double phong = pow(max(0.0, dot(R, Vv)), n);
    double blinn = pow(max(0.0, dot(N, H)), 4 * n);
    printf("%6d   %10.4f  %10.4f\n", g, phong, blinn);
  }
  printf("O pico dos dois ocorre em 45 graus (direcao de reflexao).\n");
  return 0;
}
