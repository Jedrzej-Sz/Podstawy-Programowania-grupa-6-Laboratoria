#include <iostream>
using namespace std;
int main() {
  int done, all;
  cin >> done >> all;
  if (all == 0)
    return -1;
  cout << "Wykonano: " << static_cast<double>(done) / all * 100 << "% zadań"
       << endl;
}
