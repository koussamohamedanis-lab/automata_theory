#include "alphabet.h"

bool Alphabet::addSymbol(char symbol) {
    if (symbolSet.find(symbol) != symbolSet.end()) {
        return false; // Already exists
    }
    symbols.push_back(symbol);
    symbolSet.insert(symbol);
    return true;
}

bool Alphabet::containsSymbol(char symbol) const {
    return symbolSet.find(symbol) != symbolSet.end();
}

void Alphabet::display() const {
    std::cout << "Alphabet: ";
    for (char symbol : symbols) {
        std::cout << symbol << " ";
    }
    std::cout << std::endl;
}

void Alphabet::clear() {
    symbols.clear();
    symbolSet.clear();
}
