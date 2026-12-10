/*
Exemplo 1. Descritores de regiao (forma).
Depois de segmentar, cada objeto e descrito por numeros (vetor de caracteristicas):
- area (numero de pixels), centroide (media das coordenadas) e perimetro, medido pelo codigo da cadeia
  de Freeman (sequencia de direcoes 0..7 que percorre o contorno);
- circularidade = 4 pi area / perimetro^2: 1 para o circulo, ~0.79 para o quadrado, ~0.60 para o triangulo
  (valores teoricos; na grade de pixels o perimetro medido varia um pouco com a rotacao);
- momentos invariantes de Hu (a partir dos momentos centrais normalizados eta_pq):
    phi1 = eta20 + eta02,   phi2 = (eta20 - eta02)^2 + 4 eta11^2
  invariantes a translacao, escala e rotacao.
Bons descritores mudam pouco com escala/rotacao e muito entre classes diferentes.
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

int main()
{
  const char *nomes[3] = {"circulo", "quadrado", "triangulo"};
  printf("forma      tamanho angulo    area  perimetro  centroide       circ.   phi1     phi2\n");
  for (int t = 0; t < 3; t++)
    for (auto [tam, ang] : {pair<double, double>{30, 0}, {60, 0}, {60, 0.5}}) {
      Imagem im(200, 200);
      desenhaForma(im, t, 100, 100, tam, ang);
      Descritores d = descreve(im);
      printf("%-10s %7.0f %6.1f %7.0f %10.1f  (%5.1f,%5.1f)  %5.3f  %6.4f  %7.5f\n",
             nomes[t], tam, ang, d.area, d.perimetro, d.cx, d.cy, d.circularidade, d.hu1, d.hu2);
    }
  return 0;
}
