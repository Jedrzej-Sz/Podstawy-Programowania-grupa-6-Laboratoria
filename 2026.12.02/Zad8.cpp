#include <iostream>
#include <string>
using namespace std;
int main() {
  string wejscie, bufor;
  cout << "Data (rrrr-mm-dd) : ";
  getline(cin, wejscie);
  bufor = wejscie.substr(0, 4);
  int rok, miesiac, dzien;
  rok = stoi(bufor);
  bufor = wejscie.substr(5, 2);
  miesiac = stoi(bufor);
  bufor = wejscie.substr(8, 2);
  dzien = stoi(bufor);
  cout << rok << "-" << miesiac << "-" << dzien << endl;
}
