/*
Exemplo 1. Mapeamento de textura e filtragem.
- Cada ponto da superficie recebe coordenadas de textura (u, v) em [0, 1]; a cor vem da imagem
  de textura na posicao (u * largura, v * altura) (texel).
- Em projecao perspectiva, (u, v) NAO pode ser interpolado linearmente na tela: interpola-se u/w, v/w e 1/w
  e divide-se no pixel (interpolacao perspectivamente correta).
- Filtragem de magnificacao: vizinho mais proximo (blocos) ou bilinear (media ponderada dos 4 texels).
Desenha um chao em perspectiva com textura xadrez 8x8 e, em close, a textura ampliada com os dois filtros.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const int T = 8;                           // textura 8 x 8 texels
double textura(int i, int j) { i = (i % T + T) % T; j = (j % T + T) % T; return ((i + j) & 1) ? 0.9 : 0.15; }

double vizinho(double u, double v) { return textura(int(floor(u * T)), int(floor(v * T))); }

double bilinear(double u, double v)
{
  double x = u * T - 0.5, y = v * T - 0.5;   // centros dos texels em (i + 0.5)
  int i = floor(x), j = floor(y);
  double a = x - i, b = y - j;
  return (1 - a) * (1 - b) * textura(i, j) + a * (1 - b) * textura(i + 1, j) +
         (1 - a) * b * textura(i, j + 1) + a * b * textura(i + 1, j + 1);
}

void salva(const char *nome, const vector<unsigned char> &img, int w, int h)
{
  ofstream f(nome, ios::binary);
  f << "P5\n" << w << " " << h << "\n255\n";
  f.write((char *)img.data(), img.size());
  cout << "Salvo " << nome << endl;
}

int main()
{
  // chao em perspectiva: para cada linha da tela abaixo do horizonte, a profundidade z = altura / y_tela
  const int W = 400, H = 200;
  vector<unsigned char> chao(W * H, 200);
  for (int y = H / 2 + 1; y < H; y++)
    for (int x = 0; x < W; x++) {
      double yt = double(y - H / 2) / (H / 2), xt = (2.0 * x / W - 1) * 2;
      double z = 1.0 / yt;                    // camera a altura 1 do chao
      double u = xt * z / 4, v = z / 4;       // coordenadas do chao -> (u, v), textura repetida
      chao[y * W + x] = lround(vizinho(u, v) * 255);
    }
  salva("chao_perspectiva.pgm", chao, W, H);

  // ampliacao: um quadrado de 2x2 texels ocupando 200x200 pixels
  const int S = 200;
  vector<unsigned char> amp(2 * S * S);
  for (int y = 0; y < S; y++)
    for (int x = 0; x < S; x++) {
      double u = 2.0 / T * x / S, v = 2.0 / T * y / S;
      amp[y * 2 * S + x] = lround(vizinho(u, v) * 255);
      amp[y * 2 * S + S + x] = lround(bilinear(u, v) * 255);
    }
  salva("ampliacao.pgm", amp, 2 * S, S);
  return 0;
}
