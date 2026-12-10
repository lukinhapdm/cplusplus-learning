/*
Exercicio 3. Remocao de faces traseiras (back-face culling).
Em um solido fechado, faces cuja normal aponta para longe do observador nunca sao visiveis.
Teste: a face e traseira se N . (p - olho) >= 0, com N = (v1 - v0) x (v2 - v0) (vertices em ordem
anti-horaria vista de fora). Elimina ~metade das faces antes da rasterizacao.
Para um cubo e tres posicoes de observador, listar as faces visiveis.
*/
#include <iostream>
#include <cstdio>
using namespace std;

struct V { double x, y, z; };
V sub(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

int main()
{
  V v[8];
  for (int i = 0; i < 8; i++) v[i] = {i & 1 ? 1.0 : -1.0, i & 2 ? 1.0 : -1.0, i & 4 ? 1.0 : -1.0};
  // faces com vertices em ordem anti-horaria vistos de fora
  int faces[6][4] = {{0, 2, 3, 1}, {4, 5, 7, 6}, {0, 4, 6, 2}, {1, 3, 7, 5}, {0, 1, 5, 4}, {2, 6, 7, 3}};
  const char *nomes[6] = {"tras(-z)", "frente(+z)", "esquerda(-x)", "direita(+x)", "baixo(-y)", "cima(+y)"};
  V olhos[3] = {{0, 0, 5}, {4, 3, 4}, {-5, -5, -5}};
  for (V o : olhos) {
    printf("Observador em (%g, %g, %g): visiveis ->", o.x, o.y, o.z);
    for (int f = 0; f < 6; f++) {
      V a = v[faces[f][0]], b = v[faces[f][1]], c = v[faces[f][2]];
      V n = cross(sub(b, a), sub(c, a));
      if (dot(n, sub(a, o)) < 0) printf(" %s", nomes[f]);
    }
    printf("\n");
  }
  return 0;
}
