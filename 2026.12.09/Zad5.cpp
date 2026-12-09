#include <iostream>
using namespace std;
int main() {
  cout << "Podaj wymiary tablic: ";
  int n;
  cin >> n;
  int *tab1 = new int[n];
  int *tab2 = new int[n];
  cout << "Podaj elementy tablicy 1: " << endl;
  for (int i = 0; i < n; i++) {
    cout << "Element[" << i << "]: ";
    cin >> *(tab1 + i);
  }
  cout << "Podaj elementy tablicy 2: " << endl;
  for (int i = 0; i < n; i++) {
    cout << "Element[" << i << "]: ";
    cin >> *(tab2 + i);
  }

  // Work in progress
}
