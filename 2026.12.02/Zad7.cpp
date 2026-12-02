#include <iostream>
#include <string>
using namespace std;
int main() {
  string tekst;
  int indeks, dlugosc;
  getline(cin, tekst);
  cin >> indeks >> dlugosc;
  if (indeks < 0 || dlugosc < 0)
    return -1;
  if (indeks + dlugosc > tekst.length())
    return -1;
  cout << tekst.substr(indeks, dlugosc) << endl;
}
