/*
Exercicio 1. Recorte de poligonos: algoritmo de Sutherland-Hodgman.
Recorta o poligono contra cada borda da janela, uma de cada vez. Para cada aresta (s -> p):
- s dentro, p dentro: emite p;
- s dentro, p fora:   emite a intersecao;
- s fora,  p dentro:  emite a intersecao e p;
- s fora,  p fora:    nao emite nada.
Recortar um triangulo e uma estrela contra a janela [0, 10] x [0, 10] e imprimir os vertices resultantes.
*/
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>
using namespace std;

struct P { double x, y; };

// borda: 0 = x >= 0, 1 = x <= 10, 2 = y >= 0, 3 = y <= 10
bool dentro(P p, int b) { return b == 0 ? p.x >= 0 : b == 1 ? p.x <= 10 : b == 2 ? p.y >= 0 : p.y <= 10; }

P intersecao(P s, P p, int b)
{
  double lim = (b == 0 || b == 2) ? 0 : 10, t;
  if (b < 2) t = (lim - s.x) / (p.x - s.x); else t = (lim - s.y) / (p.y - s.y);
  return {s.x + t * (p.x - s.x), s.y + t * (p.y - s.y)};
}

vector<P> recorta(vector<P> poli)
{
  for (int b = 0; b < 4 && !poli.empty(); b++) {
    vector<P> saida;
    P s = poli.back();
    for (P p : poli) {
      if (dentro(p, b)) {
        if (!dentro(s, b)) saida.push_back(intersecao(s, p, b));
        saida.push_back(p);
      } else if (dentro(s, b)) saida.push_back(intersecao(s, p, b));
      s = p;
    }
    poli = saida;
  }
  return poli;
}

void mostra(const char *nome, const vector<P> &v)
{
  printf("%s (%zu vertices):", nome, v.size());
  for (P p : v) printf(" (%.2f,%.2f)", p.x, p.y);
  printf("\n");
}

int main()
{
  vector<P> tri = {{-5, 2}, {8, 15}, {12, -3}};
  vector<P> estrela;
  for (int i = 0; i < 10; i++) {
    double a = acos(-1.0) * i / 5, r = i % 2 ? 4 : 9;
    estrela.push_back({8 + r * cos(a), 5 + r * sin(a)});
  }
  mostra("Triangulo original", tri);
  mostra("Triangulo recortado", recorta(tri));
  mostra("Estrela recortada", recorta(estrela));
  return 0;
}
