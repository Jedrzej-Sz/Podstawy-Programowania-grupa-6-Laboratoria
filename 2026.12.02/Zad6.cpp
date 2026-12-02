#include <iostream>
#include <string>
using namespace std;
int main() {
  string nazwa;
  cout << "Podaj ciąg znaków i naciśnij enter: ";
  getline(cin, nazwa);
  cout << "Długość ciągu znaków: " << nazwa.length() << endl;
}
