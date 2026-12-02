#include <iostream>
using namespace std;
int main() {
  // Bez rzutowania
  int a, b;
  cin >> a >> b;
  cout << "Średnia to: " << (a + b) / 2 << endl;

  // Z rzutowania
  cout << "Średnia to: " << static_cast<double>(a + b) / 2 << endl;
}
