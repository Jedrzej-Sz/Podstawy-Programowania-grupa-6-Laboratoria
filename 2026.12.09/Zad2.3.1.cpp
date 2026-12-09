#include <iostream>
using namespace std;
void swap(int *&a, int *&b) {
  int buf = *a;
  *a = *b;
  *b = buf;
}
int main() {
  int a = 10, b = 20;
  swap(a, b);
  cout << a << " " << b << endl;
}
