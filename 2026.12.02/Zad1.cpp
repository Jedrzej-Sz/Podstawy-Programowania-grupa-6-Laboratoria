#include <iostream>
using namespace std;
int main() {
  int a = 7;
  int b = 2;
  cout << static_cast<double>(a) / b << endl;
  cout << static_cast<double>(a / b) << endl;
}
