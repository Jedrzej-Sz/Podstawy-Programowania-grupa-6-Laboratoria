#include <iostream>
using namespace std;
int main() {
  char A = 'A';
  int Ai = (int)A;
  cout << Ai << endl;
  Ai = 66;
  A = (char)Ai;
  cout << A << endl;
}
