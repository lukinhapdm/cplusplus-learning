/*
Exemplo 2. Transformacoes projetivas 3D (matrizes 4x4).
- Projecao ortografica: descarta z (raios de projecao paralelos); preserva tamanhos.
- Projecao perspectiva (camera na origem olhando para -z, plano de projecao em z = -d):
    x' = d * x / (-z),  y' = d * y / (-z)  -> objetos distantes ficam menores.
  Em coordenadas homogeneas: P = [d 0 0 0; 0 d 0 0; 0 0 d 0; 0 0 -1 0] e depois divide por w.
- Pontos de fuga: retas paralelas (nao paralelas ao plano de projecao) convergem para um ponto.
Projeta um cubo com as duas projecoes e desenha o resultado em uma imagem PPM (wireframe).
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

const int W = 400, H = 400;
vector<unsigned char> img(W * H * 3, 255);

void pixel(int x, int y, int r, int g, int b)
{
  if (x < 0 || y < 0 || x >= W || y >= H) return;
  unsigned char *p = &img[(y * W + x) * 3];
  p[0] = r; p[1] = g; p[2] = b;
}

void linha(int x0, int y0, int x1, int y1, int r, int g, int b)   // DDA simples
{
  int n = max(abs(x1 - x0), abs(y1 - y0)) + 1;
  for (int i = 0; i <= n; i++)
    pixel(x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, r, g, b);
}

void salvaPPM(const char *nome)
{
  ofstream f(nome, ios::binary);
  f << "P6\n" << W << " " << H << "\n255\n";
  f.write((char *)img.data(), img.size());
}

struct V4 { double x, y, z, w; };

V4 mult(const double M[4][4], V4 v)
{
  double in[4] = {v.x, v.y, v.z, v.w}, out[4] = {0, 0, 0, 0};
  for (int i = 0; i < 4; i++)
    for (int k = 0; k < 4; k++) out[i] += M[i][k] * in[k];
  return {out[0], out[1], out[2], out[3]};
}

int main()
{
  // cubo de lado 2 centrado em (0.5, 0.5, -5): na frente da camera
  vector<V4> cubo;
  for (int i = 0; i < 8; i++) cubo.push_back({(i & 1 ? 1.5 : -0.5), (i & 2 ? 1.5 : -0.5), (i & 4 ? -4.0 : -6.0), 1});
  int arestas[12][2] = {{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};

  double d = 2;
  double orto[4][4] = {{1,0,0,0},{0,1,0,0},{0,0,0,0},{0,0,0,1}};
  double persp[4][4] = {{d,0,0,0},{0,d,0,0},{0,0,d,0},{0,0,-1,0}};

  for (int tipo = 0; tipo < 2; tipo++) {
    vector<pair<int, int>> tela;
    cout << (tipo ? "Perspectiva:" : "Ortografica:") << endl;
    for (V4 v : cubo) {
      V4 p = mult(tipo ? persp : orto, v);
      double x = p.x / p.w, y = p.y / p.w;        // divisao perspectiva (w = -z)
      cout << "  (" << v.x << "," << v.y << "," << v.z << ") -> (" << x << ", " << y << ")" << endl;
      // mapeia [-2, 2] da janela para a metade da imagem
      int ox = tipo ? 300 : 100;
      tela.push_back({int(ox + x * 40), int(H / 2 - y * 40)});
    }
    for (auto &a : arestas)
      linha(tela[a[0]].first, tela[a[0]].second, tela[a[1]].first, tela[a[1]].second, tipo ? 200 : 0, 0, tipo ? 0 : 200);
  }
  salvaPPM("projecoes.ppm");
  cout << "Imagem salva em projecoes.ppm (esquerda: ortografica, direita: perspectiva)" << endl;
  return 0;
}
