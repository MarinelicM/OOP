// Vjezba 8, zadatak 2: napisite klase Enemy, Goblin, Bat, Ghost i Level iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Enemy {
private:
	string ime;
	int zdravlje;
public:
	Enemy(string name, int health) {
		ime = name;
		zdravlje = health;
	}
	virtual void take_damage(int d) {
		zdravlje -= d;
	}
	virtual void print() const {
		cout << ime << " " << zdravlje << endl;
	}
	bool is_dead() {
		return zdravlje <= 0;
	}
	virtual ~Enemy() {
		cout << ime << " nestaje" << endl;
	}

};
class Goblin : public Enemy {
public:
	Goblin() :Enemy("Goblin", 20) {}
};
class Bat : public Enemy {
private:
	int broj_udaraca = 0;
public:
	Bat(): Enemy("Bat",15){}
	void take_damage(int d) override {
		broj_udaraca++;
		if (broj_udaraca % 2 == 0) {
			cout <<"Bat izbjegava udarac"<<endl;
		}
		else{
			Enemy::take_damage(d);
		}

	}

};
class Ghost : public Enemy {
public:
	Ghost() :Enemy("Ghost", 30){}
	void take_damage(int d)override {
	Enemy::take_damage(d / 2);
	}

};
class Level {
private:
	vector <Enemy*> v;
public:
	Level() {}
	void add(Enemy* e) {
		v.push_back(e);
	}
	void explode(int d) {
		for (Enemy* e : v) {
			e->take_damage(d);
		}
	}
	void print() const {
		for (Enemy* e : v) {
			e->print();
		}
	}
	int size() const {
		return v.size();
	}
	void remove_dead() {
		for (int i = 0; i < v.size(); i++) {
			if (v[i]->is_dead()) {
				delete v[i];
				v.erase(v.begin() + i);
				i--;
			}
		}
	}
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;
	~Level() {
		for (Enemy* e : v) {
			delete e;
		}
	}
};

int main()
{
	Level cave;
	cave.add(new Goblin);            // od sada je cave vlasnik neprijatelja
	cave.add(new Bat);
	cave.add(new Ghost);
	cave.add(new Goblin);
	std::cout << cave.size() << '\n';

	cave.explode(10);                // bomba pogodi sve neprijatelje
	cave.print();
	std::cout << "---\n";
	cave.explode(10);
	cave.print();
	std::cout << "---\n";
	cave.remove_dead();
	std::cout << cave.size() << '\n';
	std::cout << "--- kraj ---\n";
	return 0;                        // destruktor klase Level brise preostale neprijatelje
}

/*
Ocekivani ispis:

	4
	Goblin 10
	Bat 5
	Ghost 25
	Goblin 10
	---
	Bat izbjegne udarac
	Goblin 0
	Bat 5
	Ghost 20
	Goblin 0
	---
	Goblin nestaje
	Goblin nestaje
	2
	--- kraj ---
	Bat nestaje
	Ghost nestaje
*/
