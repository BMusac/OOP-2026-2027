#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;

class Item {
protected:
	string name;
	int unit_price;
public:
	Item(string s, int p) {
		name = s;
		unit_price = p;
	}
	virtual int price(){
		return unit_price;
	}

};

class Sale : public Item{
public:
	Sale(string s, int p) :Item(s, p) {};
	int price() override {
		return unit_price/2;
	}
	
};

class Cart{
private:
	vector <Item>items;
public:
	void add(Item i) {
		items.push_back(i);
	}

	int total() {
		int t = 0;
		for (int i = 0; i < items.size(); i++) {
			t += items[i].price();
		}

		return t;
	}

	int operator[](int index) {
		return items.at(index).price();
	}
};

bool operator==(Item& a, Item& b) {
	return a.price() == b.price();

}

int main() {
	Item i1("item 1", 5);
	Sale i2("item2", 10);

	Cart c;
	c.add(i1);
	c.add(i2);
	cout << c.total();
	cout << endl;
	cout << c[0];

	Item i3("item 3", 5);
	bool a = i1 == i3;
	cout << endl;
	cout << a;
}