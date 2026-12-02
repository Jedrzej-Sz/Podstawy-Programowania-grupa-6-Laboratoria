#include <iostream>
using namespace std;

int main() {
  double a = -3.99;
  int a1 = static_cast<int>(a);
  int a2 = a;
  cout << a1 << endl << a2 << endl;
}
