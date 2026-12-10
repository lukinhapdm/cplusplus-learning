/*
Exercicio 2. Preenchimento de poligonos por varredura (scanline).
Para cada linha y (no centro do pixel, y + 0.5):
1. calcula as intersecoes da linha com todas as arestas (ignorando arestas horizontais;
   regra semiaberta ymin <= y < ymax evita contar vertices duas vezes);
2. ordena as intersecoes em x;
3. preenche entre pares (1a-2a, 3a-4a, ...) -> regra par-impar, que trata poligonos concavos e buracos.
Preenche um poligono concavo (forma de "U") e mostra o resultado em caracteres.
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
using namespace std;

struct P { double x, y; };

int main()
{
  vector<P> poli = {{2, 1}, {38, 1}, {38, 18}, {28, 18}, {28, 7}, {12, 7}, {12, 18}, {2, 18}};
  const int W = 40, H = 20;
  vector<string> tela(H, string(W, '.'));
  for (int y = 0; y < H; y++) {
    double yc = y + 0.5;
    vector<double> xs;
    for (size_t i = 0; i < poli.size(); i++) {
      P a = poli[i], b = poli[(i + 1) % poli.size()];
      if (a.y == b.y) continue;                              // aresta horizontal
      if (a.y > b.y) swap(a, b);
      if (yc < a.y || yc >= b.y) continue;                   // regra semiaberta
      xs.push_back(a.x + (yc - a.y) * (b.x - a.x) / (b.y - a.y));
    }
    sort(xs.begin(), xs.end());
    for (size_t k = 0; k + 1 < xs.size(); k += 2)
      for (int x = (int)ceil(xs[k] - 0.5); x < xs[k + 1] - 0.5 && x < W; x++) if (x >= 0) tela[y][x] = '#';
  }
  for (int y = H - 1; y >= 0; y--) cout << tela[y] << endl;   // y cresce para cima
  return 0;
}
