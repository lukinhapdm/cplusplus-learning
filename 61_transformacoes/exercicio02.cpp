/*
Exercicio 2. Pipeline de visualizacao 3D: modelo -> camera (lookAt) -> perspectiva -> tela.
- lookAt(olho, alvo, cima) monta a base da camera: w = normaliza(olho - alvo), u = normaliza(cima x w), v = w x u,
  e leva o mundo para o sistema da camera (camera na origem olhando para -z).
- Perspectiva com campo de visao fov: f = 1 / tan(fov / 2), x_ndc = f * x / (-z) / aspecto, y_ndc = f * y / (-z).
- Viewport: x_tela = (x_ndc + 1) * W / 2, y_tela = (1 - y_ndc) * H / 2.
Gera 8 imagens PGM de um cubo visto por uma camera que gira ao redor dele (orbita_0.pgm ... orbita_7.pgm).
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <string>
using namespace std;

const int W = 300, H = 300;
const double PI = acos(-1.0);

struct V3 { double x, y, z; };
V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
V3 norm(V3 a) { double l = sqrt(dot(a, a)); return {a.x / l, a.y / l, a.z / l}; }

void linha(vector<unsigned char> &img, int x0, int y0, int x1, int y1)
{
  int n = max(abs(x1 - x0), abs(y1 - y0)) + 1;
  for (int i = 0; i <= n; i++) {
    int x = x0 + (x1 - x0) * i / n, y = y0 + (y1 - y0) * i / n;
    if (x >= 0 && y >= 0 && x < W && y < H) img[y * W + x] = 0;
  }
}

int main()
{
  vector<V3> cubo;
  for (int i = 0; i < 8; i++) cubo.push_back({i & 1 ? 1.0 : -1.0, i & 2 ? 1.0 : -1.0, i & 4 ? 1.0 : -1.0});
  int arestas[12][2] = {{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};
  double f = 1 / tan(60 * PI / 180 / 2);

  for (int q = 0; q < 8; q++) {
    double ang = 2 * PI * q / 8;
    V3 olho = {5 * sin(ang), 3, 5 * cos(ang)}, alvo = {0, 0, 0}, cima = {0, 1, 0};
    V3 w = norm(olho - alvo), u = norm(cross(cima, w)), v = cross(w, u);

    vector<pair<int, int>> tela;
    for (V3 p : cubo) {
      V3 d = p - olho;
      V3 c = {dot(d, u), dot(d, v), dot(d, w)};                  // coordenadas de camera
      double xn = f * c.x / -c.z, yn = f * c.y / -c.z;            // NDC (aspecto 1)
      tela.push_back({int((xn + 1) * W / 2), int((1 - yn) * H / 2)});
    }
    vector<unsigned char> img(W * H, 255);
    for (auto &a : arestas) linha(img, tela[a[0]].first, tela[a[0]].second, tela[a[1]].first, tela[a[1]].second);
    string nome = "orbita_" + to_string(q) + ".pgm";
    ofstream out(nome, ios::binary);
    out << "P5\n" << W << " " << H << "\n255\n";
    out.write((char *)img.data(), img.size());
    cout << "Salvo " << nome << endl;
  }
  return 0;
}
