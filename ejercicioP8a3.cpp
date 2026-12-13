#include <bits/stdc++.h>
using namespace std;

int nT, mM, P[900][70];
int EF[900][70];
mt19937 Rand(random_device{}());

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

int RandomSearch(vector<int> &BS) {
  vector<int> S;
  int mk, bmk = INT_MAX;
  S.resize(nT);
  iota(S.begin(), S.end(), 0);
  for (int a = 1000; a > 0; a--) {
    shuffle(S.begin(), S.end(), Rand);
    mk = makespan(S);
    if (mk < bmk) {
      bmk = mk;
      BS = S;
    }
  }
  return bmk;
}

int main() {
  cargar("flowshop/br66");
  cout << nT << "x" << mM << "\n";
  vector<int> BS;
  int mejor = RandomSearch(BS);
  cout << "Mejor makespan: " << mejor << "\n";
  cout << "Secuencia: ";
  for (int j : BS)
    cout << j << " ";
  cout << "\n";
  return 0;
}