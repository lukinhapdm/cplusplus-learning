/*
Exercicio 1. Conversao de imagem colorida para tons de cinza.
Comparar tres metodos em uma imagem sintetica com faixas vermelha, verde e azul de mesma intensidade:
- media simples: (R + G + B) / 3            -> as tres faixas ficam iguais;
- luminancia (ITU-R BT.601): 0.299 R + 0.587 G + 0.114 B  -> verde parece mais claro, azul mais escuro;
- valor (HSV): max(R, G, B)                -> todas ficam brancas.
Gera cinza_media.pgm, cinza_luminancia.pgm e cinza_valor.pgm.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

int main()
{
  const int W = 300, H = 100;
  vector<double> R(W * H), G(W * H), B(W * H);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      int i = y * W + x, faixa = x / 100;
      R[i] = faixa == 0; G[i] = faixa == 1; B[i] = faixa == 2;
    }
  const char *nomes[3] = {"cinza_media.pgm", "cinza_luminancia.pgm", "cinza_valor.pgm"};
  for (int m = 0; m < 3; m++) {
    vector<unsigned char> cinza(W * H);
    for (int i = 0; i < W * H; i++) {
      double c = m == 0 ? (R[i] + G[i] + B[i]) / 3 : m == 1 ? 0.299 * R[i] + 0.587 * G[i] + 0.114 * B[i] : max({R[i], G[i], B[i]});
      cinza[i] = lround(c * 255);
    }
    cout << nomes[m] << ": vermelho = " << int(cinza[50]) << ", verde = " << int(cinza[150]) << ", azul = " << int(cinza[250]) << endl;
    ofstream f(nomes[m], ios::binary);
    f << "P5\n" << W << " " << H << "\n255\n";
    f.write((char *)cinza.data(), cinza.size());
  }
  return 0;
}
