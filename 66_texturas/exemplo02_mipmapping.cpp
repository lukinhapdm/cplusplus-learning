/*
Exemplo 2. Minificacao e mipmapping.
Quando muitos texels caem em um so pixel (objeto distante), amostrar um unico texel causa aliasing
(padroes de moire, cintilacao). Solucao: mipmap = piramide de versoes pre-filtradas da textura
(nivel 0 = original, nivel k = media de blocos 2^k x 2^k). Escolhe-se o nivel
    L = log2(texels por pixel)
e amostra-se nele (com interpolacao entre dois niveis: filtragem trilinear).
Desenha o mesmo chao xadrez distante sem e com mipmap: sem_mipmap.pgm e com_mipmap.pgm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const int T = 256;                         // textura 256 x 256 com casas de 8 texels

int main()
{
  vector<vector<double>> mip;              // mip[k] tem (T >> k)^2 texels
  vector<double> base(T * T);
  for (int j = 0; j < T; j++)
    for (int i = 0; i < T; i++) base[j * T + i] = (((i / 8) + (j / 8)) & 1) ? 1.0 : 0.0;
  mip.push_back(base);
  for (int n = T / 2; n >= 1; n /= 2) {    // cada nivel e a media 2x2 do anterior
    const vector<double> &a = mip.back();
    vector<double> b(n * n);
    for (int j = 0; j < n; j++)
      for (int i = 0; i < n; i++)
        b[j * n + i] = (a[2 * j * 2 * n + 2 * i] + a[2 * j * 2 * n + 2 * i + 1] + a[(2 * j + 1) * 2 * n + 2 * i] + a[(2 * j + 1) * 2 * n + 2 * i + 1]) / 4;
    mip.push_back(b);
  }
  cout << "Niveis de mipmap: " << mip.size() << " (de " << T << "x" << T << " ate 1x1)" << endl;

  auto amostra = [&](int k, double u, double v) {
    int n = T >> k;
    int i = ((int(floor(u * n)) % n) + n) % n, j = ((int(floor(v * n)) % n) + n) % n;
    return mip[k][j * n + i];
  };

  const int W = 400, H = 200;
  for (int modo = 0; modo < 2; modo++) {
    vector<unsigned char> img(W * H, 128);
    for (int y = H / 2 + 1; y < H; y++)
      for (int x = 0; x < W; x++) {
        double yt = double(y - H / 2) / (H / 2), z = 1 / yt;
        double u = (2.0 * x / W - 1) * 2 * z / 2, v = z / 2;
        double c;
        if (modo == 0) c = amostra(0, u, v);
        else {
          // texels por pixel ~ variacao de v entre linhas vizinhas
          double dv = fabs(1 / yt - 1 / (yt + 2.0 / H)) / 2 * T;
          double L = max(0.0, log2(max(dv, 1e-9)));
          int k0 = min((int)mip.size() - 1, int(L)), k1 = min((int)mip.size() - 1, k0 + 1);
          double f = L - int(L);
          c = (1 - f) * amostra(k0, u, v) + f * amostra(k1, u, v);   // trilinear (sem bilinear dentro do nivel)
        }
        img[y * W + x] = lround(c * 255);
      }
    const char *nome = modo ? "com_mipmap.pgm" : "sem_mipmap.pgm";
    ofstream f(nome, ios::binary);
    f << "P5\n" << W << " " << H << "\n255\n";
    f.write((char *)img.data(), img.size());
    cout << "Salvo " << nome << endl;
  }
  return 0;
}
