/*
Exemplo 3. Rasterizacao de triangulos e visibilidade com z-buffer.
- Rasterizacao por coordenadas baricentricas: para cada pixel do retangulo envolvente,
  calcula (l0, l1, l2) com funcoes de aresta; o pixel esta dentro se todas forem >= 0.
  Os mesmos pesos interpolam cor e profundidade.
- Z-buffer: guarda a menor profundidade ja desenhada em cada pixel; um fragmento so e escrito
  se for mais proximo. Funciona com qualquer ordem de desenho e com interpenetracao
  (onde o algoritmo do pintor, que ordena objetos inteiros, falha).
Dois triangulos que se cruzam: saida zbuffer.ppm (correto) e pintor.ppm (errado: um cobre o outro inteiro).
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Vtx { double x, y, z; double r, g, b; };
const int W = 300, H = 300;

double aresta(double ax, double ay, double bx, double by, double px, double py)
{
  return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void triangulo(const Vtx &a, const Vtx &b, const Vtx &c, vector<unsigned char> &img, vector<double> *zbuf)
{
  double area = aresta(a.x, a.y, b.x, b.y, c.x, c.y);
  int x0 = max(0, (int)min({a.x, b.x, c.x})), x1 = min(W - 1, (int)max({a.x, b.x, c.x}));
  int y0 = max(0, (int)min({a.y, b.y, c.y})), y1 = min(H - 1, (int)max({a.y, b.y, c.y}));
  for (int y = y0; y <= y1; y++)
    for (int x = x0; x <= x1; x++) {
      double px = x + 0.5, py = y + 0.5;
      double l0 = aresta(b.x, b.y, c.x, c.y, px, py) / area;
      double l1 = aresta(c.x, c.y, a.x, a.y, px, py) / area;
      double l2 = 1 - l0 - l1;
      if (l0 < 0 || l1 < 0 || l2 < 0) continue;
      double z = l0 * a.z + l1 * b.z + l2 * c.z;
      if (zbuf) { if (z >= (*zbuf)[y * W + x]) continue; (*zbuf)[y * W + x] = z; }
      unsigned char *p = &img[(y * W + x) * 3];
      p[0] = lround(255 * (l0 * a.r + l1 * b.r + l2 * c.r));
      p[1] = lround(255 * (l0 * a.g + l1 * b.g + l2 * c.g));
      p[2] = lround(255 * (l0 * a.b + l1 * b.b + l2 * c.b));
    }
}

void salva(const char *nome, const vector<unsigned char> &img)
{
  ofstream f(nome, ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo " << nome << endl;
}

int main()
{
  // vermelho inclinado (perto a esquerda, longe a direita) e azul ao contrario -> se cruzam no meio
  Vtx t1[3] = {{20, 60, 0.1, 1, 0.2, 0.2}, {280, 100, 0.9, 1, 0.6, 0.6}, {40, 260, 0.1, 0.8, 0, 0}};
  Vtx t2[3] = {{20, 120, 0.9, 0.6, 0.6, 1}, {280, 40, 0.1, 0.2, 0.2, 1}, {270, 280, 0.1, 0, 0, 0.8}};

  vector<unsigned char> img(W * H * 3, 255);
  vector<double> zbuf(W * H, 1e9);
  triangulo(t1[0], t1[1], t1[2], img, &zbuf);
  triangulo(t2[0], t2[1], t2[2], img, &zbuf);
  salva("zbuffer.ppm", img);

  // pintor: ordena pela profundidade media e desenha do mais distante ao mais proximo (empate -> ordem fixa)
  fill(img.begin(), img.end(), 255);
  triangulo(t1[0], t1[1], t1[2], img, nullptr);
  triangulo(t2[0], t2[1], t2[2], img, nullptr);
  salva("pintor.ppm", img);
  return 0;
}
