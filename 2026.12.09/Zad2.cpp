#include <iostream>
using namespace std;
int main() {
  int tab[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  int *wsk;
  wsk = &tab[0];
  wsk++;
  wsk++;
  wsk++;
  wsk++;
  wsk++;
  wsk++;
  wsk++;
  *wsk = 77;
  for (int i = 0; i < 10; i++) {
    cout << tab[i] << " ";
  }
  cout << endl;
  return 0;
}
