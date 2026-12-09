#include <iostream>
using namespace std;
int main() {
  const int w = 5;
  int tab[w] = {420, 2137, 69, 67, 13};
  int *ptr = &tab[0];
  for (int i = 0; i < w; i++) {
    cout << "Indeks: " << i << " Wskaźnik: " << ptr << " Wartość: " << *(ptr)
         << endl;
    ptr++;
  }
}
