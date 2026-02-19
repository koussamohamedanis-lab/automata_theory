#include "grammar.h"
#include <algorithm>
#include <cctype>

std::string Grammar::trim(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

bool Grammar::isValidNonTerminalFormat(const std::string& symbol) const {
    return !symbol.empty() && symbol[0] == '<' && symbol[symbol.length() - 1] == '>';
}

bool Grammar::nonTerminalExists(const std::string& nonTerminal) const {
    return nonTerminals.find(nonTerminal) != nonTerminals.end();
}

bool Grammar::addTerminal(char symbol) {
    return terminals.addSymbol(symbol);
}

bool Grammar::addNonTerminal(const std::string& nonTerminal) {
    if (!isValidNonTerminalFormat(nonTerminal)) {
        std::cout << "Error: Non-terminal must be in format <name>." << std::endl;
        return false;
    }
    if (nonTerminalExists(nonTerminal)) {
        std::cout << "Error: Non-terminal already exists." << std::endl;
        return false;
    }
    nonTerminals.insert(nonTerminal);
    return true;
}

bool Grammar::setAxiom(const std::string& axiomStr) {
    if (!isValidNonTerminalFormat(axiomStr)) {
        std::cout << "Error: Axiom must be in format <name>." << std::endl;
        return false;
    }
    if (!nonTerminalExists(axiomStr)) {
        std::cout << "Error: Axiom must be defined as a non-terminal." << std::endl;
        return false;
    }
    axiom = axiomStr;
    return true;
}

bool Grammar::validateRightHandSide(const std::string& rhs) const {
    std::string trimmedRhs = trim(rhs);
    
    if (trimmedRhs.empty()) {
        return true; // Epsilon production
    }

    size_t i = 0;
    while (i < trimmedRhs.length()) {
        if (trimmedRhs[i] == '<') {
            size_t closingPos = trimmedRhs.find('>', i);
            if (closingPos == std::string::npos) {
                std::cout << "Error: Malformed non-terminal in RHS." << std::endl;
                return false;
            }
            std::string nonTerminal = trimmedRhs.substr(i, closingPos - i + 1);
            if (!nonTerminalExists(nonTerminal)) {
                std::cout << "Error: Non-terminal '" << nonTerminal << "' not defined." << std::endl;
                return false;
            }
            i = closingPos + 1;
        } else {
            if (!terminals.containsSymbol(trimmedRhs[i])) {
                std::cout << "Error: Symbol '" << trimmedRhs[i] << "' not in alphabet." << std::endl;
                return false;
            }
            i++;
        }
    }
    return true;
}

bool Grammar::addRule(const Rule& rule) {
    // Validate LHS
    if (!isValidNonTerminalFormat(rule.leftHandSide)) {
        std::cout << "Error: Left-hand side must be in format <name>." << std::endl;
        return false;
    }
    if (!nonTerminalExists(rule.leftHandSide)) {
        std::cout << "Error: Non-terminal '" << rule.leftHandSide << "' not defined." << std::endl;
        return false;
    }

    // Validate RHS
    if (!validateRightHandSide(rule.rightHandSide)) {
        return false;
    }

    productionRules.push_back(rule);
    return true;
}

std::vector<std::string> Grammar::generateWords(int maxLength) {
    std::vector<std::string> allWords;
    std::set<std::string> currentGeneration;
    
    currentGeneration.insert(axiom);
    allWords.push_back(axiom);

    for (int length = 1; length < maxLength; ++length) {
        std::set<std::string> nextGeneration;

        for (const auto& word : currentGeneration) {
            // Try to apply each rule
            size_t pos = word.find('<');
            if (pos != std::string::npos) {
                // Find the non-terminal at this position
                size_t closingPos = word.find('>', pos);
                if (closingPos != std::string::npos) {
                    std::string nonTerminal = word.substr(pos, closingPos - pos + 1);

                    // Apply all rules with this non-terminal on LHS
                    for (const auto& rule : productionRules) {
                        if (rule.leftHandSide == nonTerminal) {
                            std::string newWord = word.substr(0, pos) + rule.rightHandSide + 
                                                word.substr(closingPos + 1);
                            if (newWord.find('<') == std::string::npos) {
                                allWords.push_back(newWord);
                            } else {
                                nextGeneration.insert(newWord);
                            }
                        }
                    }
                }
            }
        }
        currentGeneration = nextGeneration;
    }

    return allWords;
}

void Grammar::display() const {
    std::cout << "\n========== GRAMMAR ==========\n";
    terminals.display();
    
    std::cout << "Non-Terminals: ";
    for (const auto& nt : nonTerminals) {
        std::cout << nt << " ";
    }
    std::cout << std::endl;

    std::cout << "Axiom: " << axiom << std::endl;

    std::cout << "Production Rules:\n";
    for (const auto& rule : productionRules) {
        std::cout << "  " << rule.leftHandSide << " -> " << rule.rightHandSide << std::endl;
    }
    std::cout << "============================\n" << std::endl;
}
