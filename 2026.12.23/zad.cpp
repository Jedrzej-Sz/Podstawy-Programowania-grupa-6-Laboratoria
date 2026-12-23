#include <iostream>
#include <ostream>
using namespace std;
struct Punkt {
  int x;
  int y;
};
struct Prostokat {
  int a;
  int b;
};
struct trojkat {
  int a;
  int b;
  int c;
};
struct Ksiazka {
  string tytul;
  string autor;
  int rok_wydania;
  int liczba_stron;
};
struct Produkt {
  string nazwa;
  double cena;
  int magazynowane_sztuki;
};
void zad1(Punkt x) {
  x.x = 21;
  x.y = 37;
  cout << "x: " << x.x << " y: " << x.y << endl;
}
int zad2(Prostokat p) { return p.a * p.b; }
void zad3(trojkat trojkat_1, trojkat *trojkat_2) {
  trojkat_2->a = trojkat_1.a;
  trojkat_2->b = trojkat_1.b;
  trojkat_2->c = trojkat_1.c;
}
void wyswietl_ksiazke(Ksiazka a) {
  cout << "Autor: " << a.autor << endl
       << "Tytuł: " << a.tytul << endl
       << "Rok wydania: " << a.rok_wydania << endl
       << "Liczba stron: " << a.liczba_stron << endl;
}
void zad4() {
  Ksiazka a = {"Test1", "Testowy1", 2137, 420},
          b = {"Test2", "Testowy2", 1998, 69};
  wyswietl_ksiazke(a);
  wyswietl_ksiazke(b);
}
void Wprowadz_produkt(Produkt *p) {
  cout << "Podaj nazwę: ";
  cin >> p->nazwa;
  cout << "Podaj cenę: ";
  cin >> p->cena;
  cout << "Podaj ile sztuk jest w magazynie: ";
  cin >> p->magazynowane_sztuki;
}
void zad5() {
  Produkt produkty[5];
  for (int i = 0; i < 5; i++) {
    Wprowadz_produkt(&produkty[i]);
  }
  cout << "Nazwa produktu" << "\t|\t" << "Cena produktu" << "\t|\t"
       << "Magazynowane sztuki" << endl;
  for (int i = 0; i < 5; i++) {
    cout << produkty[i].nazwa << "\t|\t" << produkty[i].cena << "\t|\t"
         << produkty[i].magazynowane_sztuki << endl;
  }
}

int main() {}
