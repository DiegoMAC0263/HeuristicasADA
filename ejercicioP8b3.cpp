#include <bits/stdc++.h>
using namespace std;

int nT, mM, P[900][70];
int EF[900][70], LS[900][70];
mt19937 Rand(time(0));

void cargar(string nombre) {
  ifstream archivo(nombre);
  archivo >> nT >> mM;
  int basura;
  for (int j = 0; j < nT; j++)
    for (int i = 0; i < mM; i++)
      archivo >> basura >> P[j][i];
}

int makespan(vector<int> &S) {
  fill(&EF[0][0], &EF[0][mM], 0);
  int k = 1;
  for (auto j : S) {
    EF[k][0] = EF[k - 1][0] + P[j][0];
    for (int i = 1; i < mM; i++)
      EF[k][i] = max(EF[k - 1][i], EF[k][i - 1]) + P[j][i];
    k++;
  }
  return EF[S.size()][mM - 1];
}

void PrioridadNEH(vector<int> &Orden) {
  vector<int> TT;
  TT.resize(nT);
  for (int j = 0; j < nT; j++) {
    int t = 0;
    for (int i = 0; i < mM; i++)
      t = t + P[j][i];
    TT[j] = t;
  }
  Orden.resize(nT);
  iota(Orden.begin(), Orden.end(), 0);
  sort(Orden.begin(), Orden.end(), [&TT](const int &i, const int &j) {
    return (TT[i] > TT[j] or (TT[i] == TT[j] and i < j));
  });
}

tuple<int, vector<int>::iterator> MejorPosicionInsercion(vector<int> &S,
                                                         int nj) {
  fill(&EF[0][0], &EF[0][mM], 0);
  for (int k = 1; k <= (int)S.size(); k++) {
    int j = S[k - 1];
    EF[k][0] = EF[k - 1][0] + P[j][0];
    for (int i = 1; i < mM; i++)
      EF[k][i] = max(EF[k - 1][i], EF[k][i - 1]) + P[j][i];
  }

  for (int k = 0; k <= (int)S.size(); k++) {
    EF[k][0] += P[nj][0];
    for (int i = 1; i < mM; i++)
      EF[k][i] = max(EF[k][i], EF[k][i - 1]) + P[nj][i];
  }

  fill(&LS[S.size()][0], &LS[S.size()][mM], 0);
  for (int k = (int)S.size() - 1; k >= 0; k--) {
    int j = S[k];
    LS[k][mM - 1] = LS[k + 1][mM - 1] + P[j][mM - 1];
    for (int i = mM - 2; i >= 0; i--)
      LS[k][i] = max(LS[k][i + 1], LS[k + 1][i]) + P[j][i];
  }

  int bmk = INT_MAX, mk, pos = 0;
  for (int k = 0; k <= (int)S.size(); k++) {
    mk = 0;
    for (int i = 0; i < mM; i++)
      if (mk < EF[k][i] + LS[k][i])
        mk = EF[k][i] + LS[k][i];
    if (mk < bmk) {
      bmk = mk;
      pos = k;
    }
  }
  return {bmk, S.begin() + pos};
}

int main() {
  vector<int> ss;
  cargar("flowshop/br66");
  cout << "Ejemplo de aceleracion de Taillard\n";
  ss = {3};
  cout << makespan(ss) << "\n";
  for (auto &j : {4, 0, 1, 2, 5}) {
    int mk;
    vector<int>::iterator pj;
    tie(mk, pj) = MejorPosicionInsercion(ss, j);
    ss.insert(pj, j);
    cout << mk << ": ";
    for (auto &x : ss)
      cout << x << ",";
    cout << "\n";
  }
}