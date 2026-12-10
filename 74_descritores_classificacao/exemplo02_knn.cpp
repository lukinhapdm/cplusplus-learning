/*
Exemplo 2. Classificacao supervisionada: k vizinhos mais proximos (k-NN) e distancia minima.
- Conjunto de treino: vetores de caracteristicas com a classe conhecida.
- Distancia minima: calcula o centroide (media) de cada classe e escolhe a classe do centroide mais proximo.
- k-NN: encontra os k exemplos de treino mais proximos e vota na classe majoritaria
  (fronteiras de decisao mais flexiveis; k impar evita empate com 2 classes).
- Normalizar as caracteristicas (z-score) evita que uma com valores grandes domine a distancia.
Dados sinteticos: 3 classes gaussianas em 2D; avalia a acuracia em um conjunto de teste separado.
*/
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <algorithm>
#include <cstdio>
using namespace std;

struct Amostra { double x, y; int classe; };

vector<Amostra> gera(int n, mt19937 &rng)
{
  double cx[3] = {2, 5, 3.5}, cy[3] = {2, 2, 5};
  normal_distribution<double> N(0, 1.1);
  vector<Amostra> v;
  for (int c = 0; c < 3; c++)
    for (int i = 0; i < n; i++) v.push_back({cx[c] + N(rng), cy[c] + N(rng), c});
  return v;
}

int knn(const vector<Amostra> &treino, double x, double y, int k)
{
  vector<pair<double, int>> d;
  for (auto &a : treino) d.push_back({hypot(a.x - x, a.y - y), a.classe});
  partial_sort(d.begin(), d.begin() + k, d.end());
  int votos[3] = {0, 0, 0};
  for (int i = 0; i < k; i++) votos[d[i].second]++;
  return max_element(votos, votos + 3) - votos;
}

int main()
{
  mt19937 rng(12);
  vector<Amostra> treino = gera(60, rng), teste = gera(200, rng);
  double mx[3] = {0}, my[3] = {0}, n[3] = {0};
  for (auto &a : treino) { mx[a.classe] += a.x; my[a.classe] += a.y; n[a.classe]++; }
  for (int c = 0; c < 3; c++) { mx[c] /= n[c]; my[c] /= n[c]; printf("Centroide da classe %d: (%.2f, %.2f)\n", c, mx[c], my[c]); }

  int acertoMin = 0;
  for (auto &a : teste) {
    int melhor = 0;
    for (int c = 1; c < 3; c++) if (hypot(a.x - mx[c], a.y - my[c]) < hypot(a.x - mx[melhor], a.y - my[melhor])) melhor = c;
    acertoMin += melhor == a.classe;
  }
  printf("\nDistancia minima: acuracia %.1f%%\n", 100.0 * acertoMin / teste.size());
  for (int k : {1, 5, 15}) {
    int acerto = 0;
    for (auto &a : teste) acerto += knn(treino, a.x, a.y, k) == a.classe;
    printf("k-NN com k = %2d:  acuracia %.1f%%\n", k, 100.0 * acerto / teste.size());
  }
  printf("(k = 1 se ajusta demais ao treino; k maior suaviza a fronteira)\n");
  return 0;
}
