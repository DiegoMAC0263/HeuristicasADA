#include <bits/stdc++.h>
using namespace std;

int nT, mM, P[900][70];
int EF[900][70];

void cargar(string nombre) {
  ifstream archivo(nombre);
  archivo >> nT >> mM;
  int basura;
  for (int j = 0; j < nT; j++)
    for (int i = 0; i < mM; i++)
      archivo >> basura >> P[j][i];
}

int makespan(vector<int> &S) {
  fill_n(&EF[0][0], mM, 0);
  int f = 1;
  for (auto j : S) {
    EF[f][0] = EF[f - 1][0] + P[j][0];
    for (int i = 1; i < mM; i++)
      EF[f][i] = max(EF[f - 1][i], EF[f][i - 1]) + P[j][i];
    f++;
  }
  return EF[S.size()][mM - 1];
}

int main() {
  cargar("flowshop/br66");
  cout << nT << "x" << mM << "\n";
  vector<int> S;
  S = {0, 4, 3};
  cout << makespan(S) << "\n";
  S = {4, 0, 3};
  cout << makespan(S) << "\n";
  S = {4, 3, 0};
  cout << makespan(S) << "\n";
  return 0;
}
