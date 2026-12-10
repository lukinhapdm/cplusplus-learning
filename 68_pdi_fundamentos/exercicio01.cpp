/*
Exercicio 1. Vizinhanca, conectividade e distancias entre pixels.
- Vizinhanca-4 de p = (x, y): (x+-1, y), (x, y+-1). Vizinhanca-8: inclui as 4 diagonais.
- Distancias de p = (x1, y1) a q = (x2, y2):
    Euclidiana  De = sqrt((x1-x2)^2 + (y1-y2)^2)
    City-block  D4 = |x1-x2| + |y1-y2|        (pixels com D4 <= r formam um losango)
    Chessboard  D8 = max(|x1-x2|, |y1-y2|)     (pixels com D8 <= r formam um quadrado)
Imprimir as tres distancias de cada pixel de uma grade 9x9 ao pixel central.
*/
#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

int main()
{
  const char *nomes[3] = {"Euclidiana (arredondada)", "City-block D4", "Chessboard D8"};
  for (int t = 0; t < 3; t++) {
    printf("%s:\n", nomes[t]);
    for (int y = -4; y <= 4; y++) {
      for (int x = -4; x <= 4; x++) {
        double d = t == 0 ? sqrt(x * x + y * y) : t == 1 ? abs(x) + abs(y) : max(abs(x), abs(y));
        printf("%3.0f", d);
      }
      printf("\n");
    }
  }
  printf("Vizinhos-4 de (5,5): (4,5) (6,5) (5,4) (5,6)\n");
  printf("Vizinhos-8 de (5,5): os 4 acima mais (4,4) (6,4) (4,6) (6,6)\n");
  return 0;
}
