/*
Exercicio 2. Radiosidade em uma caixa 2D ("flatland").
O metodo de radiosidade divide as superficies em retalhos (patches) e resolve a troca de energia difusa:
    B_i = E_i + rho_i * soma_j F_ij B_j
E = emissao, rho = refletancia, F_ij = fator de forma (fracao da energia que sai de i e chega em j).
Em 2D, para retalhos pequenos: F_ij ~ cos(ti) cos(tj) / (2 r) * comprimento_j.
Caixa quadrada (convexa, todos se veem): teto emite luz, parede esquerda vermelha, direita verde, chao branco.
Resolve por Gauss-Seidel (cada canal RGB separado) e mostra o "sangramento de cor" (color bleeding) no chao.
*/
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>
using namespace std;

struct Patch { double cx, cy, nx, ny, len, E[3], rho[3]; };

int main()
{
  const int N = 8;                         // retalhos por lado
  const double L = 1.0 / N;
  vector<Patch> ps;
  for (int k = 0; k < N; k++) {
    double s = (k + 0.5) * L;
    ps.push_back({s, 0, 0, 1, L, {0, 0, 0}, {0.8, 0.8, 0.8}});      // chao (branco)
    ps.push_back({s, 1, 0, -1, L, {1, 1, 1}, {0.8, 0.8, 0.8}});     // teto (emissor)
    ps.push_back({0, s, 1, 0, L, {0, 0, 0}, {0.8, 0.1, 0.1}});      // parede esquerda (vermelha)
    ps.push_back({1, s, -1, 0, L, {0, 0, 0}, {0.1, 0.8, 0.1}});     // parede direita (verde)
  }
  int n = ps.size();
  vector<vector<double>> F(n, vector<double>(n, 0));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      if (i == j) continue;
      double dx = ps[j].cx - ps[i].cx, dy = ps[j].cy - ps[i].cy, r = sqrt(dx * dx + dy * dy);
      double ci = (ps[i].nx * dx + ps[i].ny * dy) / r, cj = -(ps[j].nx * dx + ps[j].ny * dy) / r;
      if (ci > 0 && cj > 0) F[i][j] = ci * cj / (2 * r) * ps[j].len;
    }
  vector<vector<double>> B(n, vector<double>(3, 0));
  for (int it = 0; it < 50; it++)
    for (int i = 0; i < n; i++)
      for (int c = 0; c < 3; c++) {
        double s = 0;
        for (int j = 0; j < n; j++) s += F[i][j] * B[j][c];
        B[i][c] = ps[i].E[c] + ps[i].rho[c] * s;
      }
  double soma = 0;
  for (int j = 0; j < n; j++) soma += F[0][j];
  printf("Soma dos fatores de forma do 1o retalho do chao: %.3f (ideal: 1)\n\n", soma);
  printf("Radiosidade do chao (esquerda -> direita):\n   x      R      G      B\n");
  for (int i = 0; i < n; i += 4) printf("%5.3f  %5.3f  %5.3f  %5.3f\n", ps[i].cx, B[i][0], B[i][1], B[i][2]);
  printf("\nPerto da parede vermelha o chao fica avermelhado (R > G); perto da verde, esverdeado.\n");
  return 0;
}
