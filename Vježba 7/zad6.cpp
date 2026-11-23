#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

struct WordCount {
    string word;
    int count;
};

string clean(const string& word) {
    string rezultat = "";

    for (char c : word) {
        if (isalpha(static_cast<unsigned char>(c))) {
            rezultat += static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
    }

    return rezultat;
}

int main() {
    ifstream datoteka("tekst.txt");
    string word;
    map<string, int> freq;

    while (datoteka >> word) {
        string w = clean(word);

        if (!w.empty()) {
            freq[w]++;
        }
    }

    cout << "Broj razlicitih rijeci: " << freq.size() << '\n';
    cout << "Rijec alice pojavljuje se: " << freq["alice"] << " puta\n";

    vector<WordCount> rijeci;

    for (const auto& par : freq) {
        rijeci.push_back({par.first, par.second});
    }

    sort(rijeci.begin(), rijeci.end(), [](const WordCount& a, const WordCount& b) {
        if (a.count != b.count) {
            return a.count > b.count;
        }
        return a.word < b.word;
    });

    cout << "5 najcescih rijeci:\n";

    for (int i = 0; i < 5 && i < rijeci.size(); i++) {
        cout << rijeci[i].word << " " << rijeci[i].count << '\n';
    }

    return 0;
}