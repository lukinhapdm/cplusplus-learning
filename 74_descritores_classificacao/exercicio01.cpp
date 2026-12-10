/*
Exercicio 1. Sistema completo de reconhecimento de formas:
imagem -> segmentacao (limiar) -> rotulacao -> descritores -> classificacao -> avaliacao.
- Gera uma imagem com 30 formas (circulos, quadrados e triangulos) de tamanho e rotacao aleatorios.
- Rotula os componentes, calcula circularidade e phi1 (Hu) de cada um.
- Classifica por distancia minima aos centroides das classes, aprendidos em formas de treino separadas.
- Mostra a matriz de confusao (linhas = classe real, colunas = classe prevista).
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <random>
using namespace std;

// imagem em tons de cinza: valores em double (0 = preto, 255 = branco)
struct Imagem {
  int w, h;
  vector<double> p;
  Imagem(int w = 0, int h = 0, double v = 0) : w(w), h(h), p(w * h, v) {}
  double &operator()(int x, int y) { return p[y * w + x]; }
  double get(int x, int y) const                   // fora da imagem: replica a borda
  {
    x = max(0, min(w - 1, x)); y = max(0, min(h - 1, y));
    return p[y * w + x];
  }
};

void salvaPGM(const Imagem &im, const string &nome)
{
  ofstream f(nome, ios::binary);
  f << "P5\n" << im.w << " " << im.h << "\n255\n";
  for (double v : im.p) f.put((char)(unsigned char)lround(max(0.0, min(255.0, v))));
  cout << "Salvo " << nome << endl;
}

// desenha uma forma binaria (255) centrada em (cx, cy): 0 = circulo, 1 = quadrado, 2 = triangulo
void desenhaForma(Imagem &im, int tipo, double cx, double cy, double tam, double ang)
{
  double c = cos(ang), s = sin(ang);
  for (int y = 0; y < im.h; y++)
    for (int x = 0; x < im.w; x++) {
      double dx = x - cx, dy = y - cy, u = c * dx + s * dy, v = -s * dx + c * dy;   // gira o pixel
      bool dentro;
      if (tipo == 0) dentro = u * u + v * v <= tam * tam;
      else if (tipo == 1) dentro = fabs(u) <= tam && fabs(v) <= tam;
      else dentro = v <= tam / 2 && v >= -tam && fabs(u) <= (v + tam) / sqrt(3.0);   // triangulo equilatero
      if (dentro) im(x, y) = 255;
    }
}

struct Descritores { double area, perimetro, cx, cy, circularidade, hu1, hu2; };

// codigo da cadeia de Freeman (vizinhanca-8) do contorno externo: direcoes 0 = leste, 1 = nordeste,
// 2 = norte, ..., 7 = sudeste (sentido anti-horario). Contorno seguido a partir do primeiro pixel da varredura.
vector<int> codigoCadeia(const Imagem &im)
{
  const int dx[8] = {1, 1, 0, -1, -1, -1, 0, 1}, dy[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  auto obj = [&](int x, int y) { return x >= 0 && y >= 0 && x < im.w && y < im.h && im.p[y * im.w + x] > 0; };
  int sx = -1, sy = -1;
  for (int i = 0; i < im.w * im.h && sx < 0; i++) if (im.p[i] > 0) { sx = i % im.w; sy = i / im.w; }
  vector<int> cod;
  if (sx < 0) return cod;
  int x = sx, y = sy, dir = 7;
  while (true) {
    int d0 = dir % 2 == 0 ? (dir + 7) % 8 : (dir + 6) % 8, d = -1;
    for (int k = 0; k < 8; k++) if (obj(x + dx[(d0 + k) % 8], y + dy[(d0 + k) % 8])) { d = (d0 + k) % 8; break; }
    if (d < 0) break;                                       // pixel isolado
    if (x == sx && y == sy && !cod.empty() && d == cod[0]) break;   // voltou ao inicio
    cod.push_back(d);
    x += dx[d]; y += dy[d]; dir = d;
  }
  return cod;
}

// descritores da regiao branca (valor > 0) da imagem
Descritores descreve(const Imagem &im)
{
  Descritores d{};
  for (int y = 0; y < im.h; y++)
    for (int x = 0; x < im.w; x++)
      if (im.p[y * im.w + x] > 0) { d.area++; d.cx += x; d.cy += y; }
  d.cx /= d.area; d.cy /= d.area;
  double m20 = 0, m02 = 0, m11 = 0;                  // momentos centrais de 2a ordem
  for (int y = 0; y < im.h; y++)
    for (int x = 0; x < im.w; x++)
      if (im.p[y * im.w + x] > 0) { double a = x - d.cx, b = y - d.cy; m20 += a * a; m02 += b * b; m11 += a * b; }
  double n20 = m20 / (d.area * d.area), n02 = m02 / (d.area * d.area), n11 = m11 / (d.area * d.area);   // normalizados
  d.hu1 = n20 + n02;
  d.hu2 = (n20 - n02) * (n20 - n02) + 4 * n11 * n11;
  // perimetro pelo codigo da cadeia: passos pares (horizontal/vertical) e impares (diagonais) com os
  // pesos corrigidos de Vossepoel e Smeulders (0.948 e 1.340), melhores que 1 e sqrt(2)
  int pares = 0, impares = 0;
  for (int c : codigoCadeia(im)) (c % 2 ? impares : pares)++;
  d.perimetro = 0.948 * pares + 1.340 * impares;
  d.circularidade = 4 * acos(-1.0) * d.area / (d.perimetro * d.perimetro);
  return d;
}

// rotulacao por busca em largura (conectividade-8); devolve uma imagem binaria por componente
vector<Imagem> componentes(const Imagem &im)
{
  vector<int> rot(im.w * im.h, 0);
  vector<Imagem> comps;
  for (int s = 0; s < im.w * im.h; s++) {
    if (!im.p[s] || rot[s]) continue;
    Imagem c(im.w, im.h);
    vector<int> pilha = {s};
    rot[s] = comps.size() + 1;
    while (!pilha.empty()) {
      int p = pilha.back(); pilha.pop_back();
      c.p[p] = 255;
      int x = p % im.w, y = p / im.w;
      for (int dy = -1; dy <= 1; dy++)
        for (int dx = -1; dx <= 1; dx++) {
          int nx = x + dx, ny = y + dy;
          if (nx < 0 || ny < 0 || nx >= im.w || ny >= im.h) continue;
          int q = ny * im.w + nx;
          if (im.p[q] && !rot[q]) { rot[q] = rot[s]; pilha.push_back(q); }
        }
    }
    comps.push_back(c);
  }
  return comps;
}

int main()
{
  mt19937 rng(21);
  uniform_real_distribution<double> tam(12, 22), ang(0, 3.1416);
  const char *nomes[3] = {"circulo", "quadrado", "triangulo"};

  // treino: 5 formas isoladas de cada classe -> centroide das caracteristicas (circularidade, phi1 * 10)
  double cen[3][2] = {{0}};
  for (int t = 0; t < 3; t++)
    for (int i = 0; i < 5; i++) {
      Imagem im(80, 80);
      desenhaForma(im, t, 40, 40, tam(rng), ang(rng));
      Descritores d = descreve(im);
      cen[t][0] += d.circularidade / 5; cen[t][1] += d.hu1 * 10 / 5;
    }
  for (int t = 0; t < 3; t++) printf("Centroide %-9s: circ %.3f  phi1*10 %.3f\n", nomes[t], cen[t][0], cen[t][1]);

  // teste: 30 formas em uma grade 6 x 5 de uma unica imagem
  Imagem cena(6 * 60, 5 * 60);
  vector<int> real;
  for (int j = 0; j < 5; j++)
    for (int i = 0; i < 6; i++) {
      int t = rng() % 3;
      real.push_back(t);
      desenhaForma(cena, t, 30 + 60 * i, 30 + 60 * j, tam(rng), ang(rng));
    }
  salvaPGM(cena, "formas.pgm");
  vector<Imagem> comps = componentes(cena);
  printf("Componentes encontrados: %zu\n", comps.size());

  int conf[3][3] = {{0}};
  for (size_t k = 0; k < comps.size(); k++) {
    Descritores d = descreve(comps[k]);
    // a ordem de varredura nao segue a grade: identifica a forma pela celula onde esta o centroide
    int celula = int(d.cy / 60) * 6 + int(d.cx / 60);
    int prev = 0;
    double melhor = 1e9;
    for (int t = 0; t < 3; t++) {
      double dist = hypot(d.circularidade - cen[t][0], d.hu1 * 10 - cen[t][1]);
      if (dist < melhor) { melhor = dist; prev = t; }
    }
    conf[real[celula]][prev]++;
  }
  printf("\nMatriz de confusao:\n%12s", "");
  for (auto n : nomes) printf("%10s", n);
  int acertos = 0;
  for (int r = 0; r < 3; r++) {
    printf("\n%-12s", nomes[r]);
    for (int p = 0; p < 3; p++) printf("%10d", conf[r][p]);
    acertos += conf[r][r];
  }
  printf("\nAcuracia: %d / %zu\n", acertos, real.size());
  return 0;
}
