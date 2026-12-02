#include <iostream>
#include <string>
using namespace std;
int main() {
  string tekst, szukane;
  getline(cin, tekst);
  cin >> szukane;
  int pos = tekst.find(szukane);
  if (pos == -1)
    cout << "Nie znaleziono";
  else {
    cout << "Pozycja w tekście: " << pos << endl;
  }
}
