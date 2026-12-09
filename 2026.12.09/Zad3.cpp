#include <iostream>
using namespace std;
int main() {
  int tabn;
  float *tab;
  cout << "Podaj ile elementów ma mieć tablica: ";
  cin >> tabn;
  tab = new float[tabn];

  for (int i = 0; i < tabn; i++) {
    *(tab + i) = i;
  }

  tab += tabn;
  tab--;

  while (1) {
    cout << *tab << " ";
    if (*tab == 0)
      break;
    tab--;
  }

  cout << endl;

  return 0;
}
