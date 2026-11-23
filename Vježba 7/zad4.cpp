// Vjezba 7, zadatak 4: napisite klasu Inventory iznad funkcije show.

#include <iostream>
#include <string>
#include <vector>
using namespace std;
class Inventory{
    private:
        vector<string> items;
        int capacity;
    public:
        Inventory(int max_items){
            capacity=max_items;
        }
        Inventory& operator+=(const string& item){
            if(items.size()<capacity){
                items.push_back(item);
            }
            return *this;
        }
        int size() const{
            return items.size();
        }
        string& operator[](int index) {
            return items[index];
        }
        const string& operator[](int index)const {
            return items[index];
        }
        explicit operator bool() const{
            return size()>0;
        }
};

void show(const Inventory& inv)
{
    if (!inv) {
        std::cout << "prazno\n";
        return;
    }
    for (std::size_t i = 0; i < inv.size(); ++i)
        std::cout << i << ": " << inv[i] << '\n';
}

int main()
{
    Inventory bag(3);
    show(bag);

    bag += "mac";
    bag += "stit";
    bag += "kljuc";
    bag += "baklja";          // ne stane
    show(bag);

    bag[0] = "zlatni mac";
    std::cout << bag[0] << ' ' << bag.size() << '\n';

    if (bag)
        std::cout << "ima predmeta\n";
    return 0;
}

/*
Ocekivani ispis:

    prazno
    0: mac
    1: stit
    2: kljuc
    zlatni mac 3
    ima predmeta
*/
