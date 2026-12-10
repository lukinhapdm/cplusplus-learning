/*
Exemplo 2. Recorte (clipping) de segmentos: algoritmo de Cohen-Sutherland.
Cada extremo recebe um codigo de 4 bits (outcode): ACIMA, ABAIXO, DIREITA, ESQUERDA da janela.
- codigo1 | codigo2 == 0  -> os dois dentro: aceita trivialmente;
- codigo1 & codigo2 != 0  -> os dois do mesmo lado de fora: rejeita trivialmente;
- caso contrario, corta o segmento na borda indicada por um extremo de fora e repete.
Recorta varios segmentos contra a janela [0, 10] x [0, 8].
*/
#include <iostream>
#include <cstdio>
using namespace std;

const int DENTRO = 0, ESQ = 1, DIR = 2, BAIXO = 4, CIMA = 8;
const double XMIN = 0, XMAX = 10, YMIN = 0, YMAX = 8;

int codigo(double x, double y)
{
  int c = DENTRO;
  if (x < XMIN) c |= ESQ; else if (x > XMAX) c |= DIR;
  if (y < YMIN) c |= BAIXO; else if (y > YMAX) c |= CIMA;
  return c;
}

bool recorta(double &x0, double &y0, double &x1, double &y1)
{
  int c0 = codigo(x0, y0), c1 = codigo(x1, y1);
  while (true) {
    if (!(c0 | c1)) return true;
    if (c0 & c1) return false;
    int c = c0 ? c0 : c1;                             // um extremo que esta fora
    double x, y;
    if (c & CIMA)       { x = x0 + (x1 - x0) * (YMAX - y0) / (y1 - y0); y = YMAX; }
    else if (c & BAIXO) { x = x0 + (x1 - x0) * (YMIN - y0) / (y1 - y0); y = YMIN; }
    else if (c & DIR)   { y = y0 + (y1 - y0) * (XMAX - x0) / (x1 - x0); x = XMAX; }
    else                { y = y0 + (y1 - y0) * (XMIN - x0) / (x1 - x0); x = XMIN; }
    if (c == c0) { x0 = x; y0 = y; c0 = codigo(x0, y0); }
    else         { x1 = x; y1 = y; c1 = codigo(x1, y1); }
  }
}

int main()
{
  double segs[][4] = {{2, 2, 8, 6}, {-3, 4, 13, 4}, {-2, -1, -1, 9}, {5, -4, 5, 12}, {-4, -2, 6, 10}, {11, 9, 14, 12}};
  for (auto &s : segs) {
    double x0 = s[0], y0 = s[1], x1 = s[2], y1 = s[3];
    printf("(%5.1f,%5.1f)-(%5.1f,%5.1f) codigos %2d,%2d -> ", x0, y0, x1, y1, codigo(x0, y0), codigo(x1, y1));
    if (recorta(x0, y0, x1, y1)) printf("(%.2f,%.2f)-(%.2f,%.2f)\n", x0, y0, x1, y1);
    else printf("rejeitado\n");
  }
  return 0;
}
