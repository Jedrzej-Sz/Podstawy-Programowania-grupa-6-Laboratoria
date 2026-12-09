#include <ctime>
#include <iomanip>
#include <iostream>
using namespace std;
float aVg(int *tab, int n) {
  float buf = 0;
  for (int i = 0; i < n; i++) {
    buf += *(tab + i);
  }
  return buf / n;
}
int main() {
  srand(time(NULL));
  cout << "Podaj rozmiary tablicy losowej: ";
  int *tab;
  int numer;
  cin >> numer;
  tab = new int[numer];
  for (int i = 0; i < numer; i++) {
    *(tab + i) = rand() % 65536;
  }
  cout << aVg(tab, numer) << endl;
}
