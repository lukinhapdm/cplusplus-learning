/*
Exemplo 2. Iluminacao global com ray tracing recursivo (Whitted).
Modelos locais (Phong) so olham para a luz; a iluminacao global considera a luz que chega de outros objetos.
O ray tracing de Whitted, para cada pixel, lanca um raio e no ponto atingido:
- raio de sombra ate a luz: se algum objeto bloqueia, so a parcela ambiente e somada;
- raio refletido R = D - 2 (D.N) N, avaliado recursivamente ate uma profundidade maxima.
Cena: tres esferas sobre um chao xadrez refletor. Saida: ray_tracing.ppm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(double k, V a) { return {k * a.x, k * a.y, k * a.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { return (1 / sqrt(dot(a, a))) * a; }

struct Esfera { V c; double r; V cor; double refl; };
vector<Esfera> esferas = {{{-1.2, 0, -4}, 1, {0.9, 0.2, 0.2}, 0.2},
                          {{1.2, 0, -4.5}, 1, {0.2, 0.3, 0.9}, 0.5},
                          {{0, -0.5, -2.8}, 0.5, {0.9, 0.9, 0.2}, 0.1}};
const double CHAO = -1;          // plano y = -1
V luz = {-3, 5, 0};

// retorna a distancia ate o objeto mais proximo (ou -1); id = -1 indica o chao
double intersecta(V o, V d, int &id)
{
  double melhor = 1e9; id = -2;
  for (int i = 0; i < (int)esferas.size(); i++) {
    V oc = o - esferas[i].c;
    double b = dot(oc, d), c = dot(oc, oc) - esferas[i].r * esferas[i].r, disc = b * b - c;
    if (disc < 0) continue;
    double t = -b - sqrt(disc);
    if (t > 1e-4 && t < melhor) { melhor = t; id = i; }
  }
  if (d.y < 0) {
    double t = (CHAO - o.y) / d.y;
    if (t > 1e-4 && t < melhor) { melhor = t; id = -1; }
  }
  return id == -2 ? -1 : melhor;
}

V traca(V o, V d, int prof)
{
  int id;
  double t = intersecta(o, d, id);
  if (t < 0) return {0.6, 0.8, 1.0};                           // ceu
  V p = o + t * d, n, cor;
  double refl;
  if (id == -1) {
    n = {0, 1, 0};
    cor = ((int(floor(p.x)) + int(floor(p.z))) & 1) ? V{0.9, 0.9, 0.9} : V{0.2, 0.2, 0.2};
    refl = 0.3;
  } else {
    n = norm(p - esferas[id].c); cor = esferas[id].cor; refl = esferas[id].refl;
  }
  V L = norm(luz - p);
  int bloq;
  double tl = intersecta(p, L, bloq);
  bool sombra = tl > 0 && tl < sqrt(dot(luz - p, luz - p));
  double dif = sombra ? 0 : max(0.0, dot(n, L));
  V H = norm(L - d);
  double esp = sombra ? 0 : pow(max(0.0, dot(n, H)), 50);
  V local = (0.1 + 0.8 * dif) * cor + V{esp, esp, esp};
  if (prof == 0 || refl == 0) return local;
  V r = d - 2 * dot(d, n) * n;
  return (1 - refl) * local + refl * traca(p, r, prof - 1);
}

int main()
{
  const int W = 480, H = 320;
  vector<unsigned char> img(W * H * 3);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      V d = norm({(2.0 * x / W - 1) * 1.5, 1 - 2.0 * y / H, -1.5});
      V c = traca({0, 0.3, 0}, d, 4);
      unsigned char *q = &img[(y * W + x) * 3];
      q[0] = lround(min(1.0, c.x) * 255); q[1] = lround(min(1.0, c.y) * 255); q[2] = lround(min(1.0, c.z) * 255);
    }
  ofstream f("ray_tracing.ppm", ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo ray_tracing.ppm" << endl;
  return 0;
}
