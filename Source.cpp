#include <iostream>
#include <algorithm>

using namespace std;


class Baterija {
private:
	int postotak;
	static int aktivnih_baterija;
public:

	Baterija(int p = 100) : postotak(p) {
		aktivnih_baterija++;
	}

	~Baterija() {
		aktivnih_baterija--;
		
	}

	Baterija(Baterija &other) : postotak(other.postotak) {
		aktivnih_baterija++;
	}

	Baterija(const Baterija &other):postotak(other.postotak){}
	void napuni(int a) {
		if (postotak + a <= 100) {
			postotak += a;
		}
	}

	void potrosi(int a) {
		if (postotak - a >= 0) {
			postotak -= a;
		}
	}

	int posto() {
		return postotak;
	}

	static int broj_aktivnih() {
		return aktivnih_baterija;
	}
};
int Baterija::aktivnih_baterija = 0;


int main() {
	Baterija b(20);
	b.napuni(50);
	b.potrosi(10);
	cout << b.posto() << endl;
	cout << b.broj_aktivnih()<<endl;
	Baterija b2(40);
	cout << b2.broj_aktivnih() << endl;
	Baterija b3 = b;
	cout << b.broj_aktivnih()<<endl;
	cout << b3.posto() << endl;
	b3.potrosi(60);
	cout << b3.broj_aktivnih();

}