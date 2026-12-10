/*
Exemplo 1. Tonalizacao (shading) de superficies poligonais.
Uma esfera aproximada por facetas (malha de latitude x longitude) pode ser tonalizada de tres formas:
- Flat (constante): uma unica normal por face -> a malha fica visivel ("facetada").
- Gouraud: calcula a iluminacao nos vertices e interpola a COR no interior da face;
  suaviza, mas perde ou "borra" brilhos especulares que caem dentro da face.
- Phong: interpola a NORMAL no interior e calcula a iluminacao por pixel; mais cara, porem mais fiel.
Saida: shading.pgm com flat | Gouraud | Phong lado a lado (malha de 12 x 8 facetas).
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const double PI = acos(-1.0);
struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(double k, V a) { return {k * a.x, k * a.y, k * a.z}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V norm(V a) { return (1 / sqrt(dot(a, a))) * a; }

const int NLON = 12, NLAT = 8;
V luz = norm({1, 1, 1}), olho = {0, 0, 1};

V normalEsfera(double lon, double lat) { return {cos(lat) * sin(lon), sin(lat), cos(lat) * cos(lon)}; }

double ilumina(V n)                         // Blinn-Phong com observador e luz distantes
{
  V h = norm(luz + olho);
  double nl = max(0.0, dot(n, luz));
  return 0.1 + 0.6 * nl + (nl > 0 ? 0.5 * pow(max(0.0, dot(n, h)), 60) : 0);
}

int main()
{
  const int S = 240;
  vector<unsigned char> img(3 * S * S, 0);
  double dLon = 2 * PI / NLON, dLat = PI / NLAT;
  for (int py = 0; py < S; py++)
    for (int px = 0; px < S; px++) {
      double x = 2.2 * px / S - 1.1, y = 1.1 - 2.2 * py / S;
      if (x * x + y * y > 1) continue;
      double z = sqrt(1 - x * x - y * y);
      double lon = atan2(x, z), lat = asin(y);
      // celula (face) e coordenadas locais (u, v) em [0, 1] dentro dela
      double fl = (lon + PI) / dLon, ft = (lat + PI / 2) / dLat;
      int i = min(NLON - 1, int(fl)), j = min(NLAT - 1, int(ft));
      double u = fl - i, v = ft - j;
      double lon0 = -PI + i * dLon, lat0 = -PI / 2 + j * dLat;
      V n00 = normalEsfera(lon0, lat0), n10 = normalEsfera(lon0 + dLon, lat0);
      V n01 = normalEsfera(lon0, lat0 + dLat), n11 = normalEsfera(lon0 + dLon, lat0 + dLat);

      double flat = ilumina(norm(n00 + n10 + n01 + n11));
      double gouraud = (1 - u) * (1 - v) * ilumina(n00) + u * (1 - v) * ilumina(n10) +
                       (1 - u) * v * ilumina(n01) + u * v * ilumina(n11);
      double phong = ilumina(norm((1 - u) * (1 - v) * n00 + u * (1 - v) * n10 + (1 - u) * v * n01 + u * v * n11));
      double val[3] = {flat, gouraud, phong};
      for (int k = 0; k < 3; k++) img[py * 3 * S + k * S + px] = lround(min(1.0, val[k]) * 255);
    }
  ofstream f("shading.pgm", ios::binary);
  f << "P5\n" << 3 * S << " " << S << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo shading.pgm (flat | Gouraud | Phong)" << endl;
  return 0;
}
