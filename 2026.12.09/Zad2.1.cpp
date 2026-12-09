#include <iostream>
using namespace std;
int main() {
  const int w = 5;
  int tab[w] = {420, 2137, 69, 67, 13};
  int *ptr[w];
  for (int i = 0; i < w; i++) {
    ptr[i] = &tab[i];
    cout << "Indeks: " << i << " Wskaźnik: " << ptr[i]
         << " Wartość: " << *ptr[i] << endl;
  }
}
