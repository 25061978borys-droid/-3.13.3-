#include <iostream>
#include <vector>
#include <string>
#include <list>
#include <fstream>
#include <sstream>

struct Zodiac {
    std::string fullName;
    std::string zodiacSign;
    int birthDate[3];
};

const int BUCKETS = 10; // Number of chains

// --- Function Prototypes ---
size_t getHash(const std::string& key);
void insertToOpenHash(std::vector<std::list<Zodiac>>& table, const Zodiac& person);
bool removeFromOpenHash(std::vector<std::list<Zodiac>>& table, const std::string& sign, const std::string& name);
std::vector<Zodiac> searchInOpenHash(const std::vector<std::list<Zodiac>>& table, const std::string& sign);

void saveOpenHashToFile(const std::vector<std::list<Zodiac>>& table, const std::string& filename);
void loadOpenHashFromFile(std::vector<std::list<Zodiac>>& table, const std::string& filename);

// UI Logic
void showMenu();
Zodiac inputZodiac();
int getSafeInt(const std::string& prompt);

int main() {
    std::vector<std::list<Zodiac>> table(BUCKETS);
    int choice;
    std::string filename;

    do {
        showMenu();
        choice = getSafeInt("Enter choice: ");
        switch (choice) {
        case 1:
            insertToOpenHash(table, inputZodiac());
            break;
        case 2: {
            std::string sign;
            std::cout << "Enter sign: "; std::cin >> sign;
            auto results = searchInOpenHash(table, sign);
            if (results.empty()) std::cout << "Not found.\n";
            else for (auto& p : results) std::cout << p.fullName << "\n";
            break;
        }
        case 3: {
            std::string sign, name;
            std::cout << "Sign: "; std::cin >> sign;
            std::cout << "Name: "; std::cin.ignore(); std::getline(std::cin, name);
            if (removeFromOpenHash(table, sign, name)) std::cout << "Deleted.\n";
            break;
        }
        case 4:
            std::cout << "File: "; std::cin >> filename;
            saveOpenHashToFile(table, filename);
            break;
        case 5:
            std::cout << "File: "; std::cin >> filename;
            loadOpenHashFromFile(table, filename);
            break;
        }
    } while (choice != 0);
    return 0;
}

// --- Logic Implementation ---

size_t getHash(const std::string& key) {
    size_t hash = 0;
    for (char ch : key) hash = hash * 31 + ch;
    return hash % BUCKETS;
}

void insertToOpenHash(std::vector<std::list<Zodiac>>& table, const Zodiac& person) {
    size_t idx = getHash(person.zodiacSign);
    table[idx].push_back(person);
}

bool removeFromOpenHash(std::vector<std::list<Zodiac>>& table, const std::string& sign, const std::string& name) {
    size_t idx = getHash(sign);
    for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
        if (it->fullName == name) {
            table[idx].erase(it);
            return true;
        }
    }
    return false;
}

std::vector<Zodiac> searchInOpenHash(const std::vector<std::list<Zodiac>>& table, const std::string& sign) {
    std::vector<Zodiac> found;
    size_t idx = getHash(sign);
    for (const auto& p : table[idx]) {
        if (p.zodiacSign == sign) found.push_back(p);
    }
    return found;
}

void saveOpenHashToFile(const std::vector<std::list<Zodiac>>& table, const std::string& filename) {
    std::ofstream out(filename);
    for (const auto& bucket : table) {
        for (const auto& p : bucket) {
            out << p.fullName << ";" << p.zodiacSign << ";" << p.birthDate[0] << ";" << p.birthDate[1] << ";" << p.birthDate[2] << "\n";
        }
    }
}

void loadOpenHashFromFile(std::vector<std::list<Zodiac>>& table, const std::string& filename) {
    std::ifstream in(filename);
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        Zodiac p;
        std::getline(ss, p.fullName, ';');
        std::getline(ss, p.zodiacSign, ';');
        std::string d, m, y;
        std::getline(ss, d, ';'); p.birthDate[0] = std::stoi(d);
        std::getline(ss, m, ';'); p.birthDate[1] = std::stoi(m);
        std::getline(ss, y, ';'); p.birthDate[2] = std::stoi(y);
        insertToOpenHash(table, p);
    }
}

void showMenu() { std::cout << "\n1. Add\n2. Search\n3. Remove\n4. Save\n5. Load\n0. Exit\n"; }
int getSafeInt(const std::string& p) { int v; std::cout << p; std::cin >> v; return v; }
Zodiac inputZodiac() { Zodiac p; std::cout << "Name: "; std::cin.ignore(); std::getline(std::cin, p.fullName); std::cout << "Sign: "; std::cin >> p.zodiacSign; p.birthDate[0] = 1; p.birthDate[1] = 1; p.birthDate[2] = 2000; return p; }