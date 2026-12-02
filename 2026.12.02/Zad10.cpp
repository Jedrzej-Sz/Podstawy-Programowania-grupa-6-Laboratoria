#include <iostream>
#include <string>
using namespace std;
int main() {
  string email;
  getline(cin, email);
  int pos = email.find("@");
  cout << "Użytkownik: " << email.substr(0, pos) << endl
       << "Domena: " << email.substr(pos + 1, email.length() - pos) << endl;
}
