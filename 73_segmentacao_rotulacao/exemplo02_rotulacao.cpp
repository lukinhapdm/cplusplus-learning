/*
Exemplo 2. Rotulacao de componentes conexos (connected component labeling).
Em uma imagem binaria, atribui um rotulo (1, 2, 3, ...) a cada regiao conectada de pixels de objeto.
Algoritmo de duas passadas com union-find:
1. varre a imagem; cada pixel de objeto olha os vizinhos ja visitados (oeste, noroeste, norte, nordeste
   para conectividade-8). Sem vizinho rotulado -> rotulo novo; com vizinhos -> menor rotulo, e registra
   que os rotulos dos vizinhos sao equivalentes (union);
2. segunda varredura troca cada rotulo pelo representante da sua classe (find) e renumera 1..K.
Mostra a diferenca entre conectividade-4 e conectividade-8 em uma pequena imagem.
*/
#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <map>
using namespace std;

vector<int> pai;
int acha(int x) { return pai[x] == x ? x : pai[x] = acha(pai[x]); }   // com compressao de caminho
void une(int a, int b) { a = acha(a); b = acha(b); if (a != b) pai[max(a, b)] = min(a, b); }

vector<vector<int>> rotula(const vector<string> &img, bool conex8, int &total)
{
  int H = img.size(), W = img[0].size();
  vector<vector<int>> rot(H, vector<int>(W, 0));
  pai.assign(1, 0);
  int prox = 1;
  int dx[4] = {-1, 0, -1, 1}, dy[4] = {0, -1, -1, -1};      // oeste, norte, noroeste, nordeste
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      if (img[y][x] != '#') continue;
      int menor = 0;
      for (int k = 0; k < (conex8 ? 4 : 2); k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 0 || ny < 0 || nx >= W || rot[ny][nx] == 0) continue;
        if (menor == 0) menor = rot[ny][nx]; else une(menor, rot[ny][nx]);
        menor = min(menor, rot[ny][nx]);
      }
      if (menor == 0) { pai.push_back(prox); menor = prox++; }
      rot[y][x] = menor;
    }
  map<int, int> renum;
  for (auto &l : rot)
    for (int &r : l)
      if (r) { int raiz = acha(r); if (!renum.count(raiz)) renum[raiz] = renum.size() + 1; r = renum[raiz]; }
  total = renum.size();
  return rot;
}

int main()
{
  vector<string> img = {
    "##....#####.....",
    "##...#.....#....",
    "..#..#.##..#..##",
    "..#..#.##..#..##",
    "...#..#####.....",
    "#.......#...#..#",
    "##.###..#....##.",
    "...###.......#.."};
  for (bool c8 : {false, true}) {
    int total;
    auto rot = rotula(img, c8, total);
    cout << "Conectividade-" << (c8 ? 8 : 4) << ": " << total << " componentes" << endl;
    for (auto &l : rot) {
      for (int r : l) cout << (r ? char(r < 10 ? '0' + r : 'A' + r - 10) : '.');
      cout << endl;
    }
  }
  return 0;
}
