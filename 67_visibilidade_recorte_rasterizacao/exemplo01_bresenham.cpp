/*
Exemplo 1. Rasterizacao de retas: DDA e Bresenham.
- Rasterizar = decidir quais pixels representam uma primitiva continua.
- DDA: anda 1 pixel no eixo de maior variacao e soma o incremento (em ponto flutuante) no outro eixo.
- Bresenham: so com inteiros. Mantem um erro e = dx * (distancia vertical a reta) e decide entre
  o pixel "do lado" e o "na diagonal" pelo sinal de e. Generalizado para todos os octantes.
Desenha retas em varias direcoes numa grade de caracteres e confere que os dois algoritmos concordam.
*/
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <string>
using namespace std;

vector<pair<int, int>> dda(int x0, int y0, int x1, int y1)
{
  vector<pair<int, int>> pts;
  int n = max(abs(x1 - x0), abs(y1 - y0));
  double x = x0, y = y0, dx = n ? double(x1 - x0) / n : 0, dy = n ? double(y1 - y0) / n : 0;
  for (int i = 0; i <= n; i++) { pts.push_back({(int)lround(x), (int)lround(y)}); x += dx; y += dy; }
  return pts;
}

vector<pair<int, int>> bresenham(int x0, int y0, int x1, int y1)
{
  vector<pair<int, int>> pts;
  int dx = abs(x1 - x0), dy = -abs(y1 - y0);
  int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
  int e = dx + dy;                                   // erro combinado nos dois eixos
  while (true) {
    pts.push_back({x0, y0});
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * e;
    if (e2 >= dy) { e += dy; x0 += sx; }             // passo em x
    if (e2 <= dx) { e += dx; y0 += sy; }             // passo em y
  }
  return pts;
}

int main()
{
  const int W = 41, H = 21;
  vector<string> tela(H, string(W, '.'));
  int cx = 20, cy = 10, fins[][2] = {{40, 14}, {30, 0}, {20, 0}, {2, 3}, {0, 18}, {12, 20}, {38, 20}, {40, 10}};
  int diferencas = 0;
  for (auto &f : fins) {
    auto b = bresenham(cx, cy, f[0], f[1]), d = dda(cx, cy, f[0], f[1]);
    for (size_t i = 0; i < b.size() && i < d.size(); i++) if (b[i] != d[i]) diferencas++;
    for (auto [x, y] : b) tela[y][x] = '#';
  }
  for (auto &l : tela) cout << l << endl;
  cout << "Pixels diferentes entre DDA e Bresenham: " << diferencas
       << " (podem surgir so em empates de arredondamento)" << endl;
  return 0;
}
