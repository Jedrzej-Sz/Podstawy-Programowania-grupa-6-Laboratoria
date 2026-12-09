#include <iostream>
using namespace std;
int main() {
  int x;
  int *ptr;
  ptr = &x;
  cout << "Podaj wartość: ";
  cin >> *ptr;
  cout << x << endl;
}
