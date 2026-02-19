#include <iostream>
#include <string>
#include "grammar.h"
#include "automaton.h"

using namespace std;

/**
 * Interactive menu for context-free grammar
 */
void grammarDemo() {
    Grammar grammar;
    int choice = 0;

    cout << "\n========== CONTEXT-FREE GRAMMAR BUILDER ==========\n";

    // Input terminals
    {
        int count;
        cout << "\nEnter the number of terminal symbols (alphabet): ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }

        for (int i = 0; i < count; ++i) {
            char symbol;
            cout << "Enter terminal symbol " << (i + 1) << ": ";
            cin >> symbol;
            while (!grammar.addTerminal(symbol)) {
                cout << "Symbol already exists. Try again: ";
                cin >> symbol;
            }
        }
    }

    // Input non-terminals
    {
        int count;
        cout << "\nEnter the number of non-terminals: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }
        cin.ignore(); // Clear input buffer

        for (int i = 0; i < count; ++i) {
            string nonTerminal;
            cout << "Enter non-terminal " << (i + 1) << " (format: <S>): ";
            getline(cin, nonTerminal);
            while (!grammar.addNonTerminal(nonTerminal)) {
                cout << "Try again (format: <S>): ";
                getline(cin, nonTerminal);
            }
        }
    }

    // Set axiom
    {
        string axiom;
        cout << "\nEnter the axiom (start symbol, format: <S>): ";
        cin.ignore();
        getline(cin, axiom);
        while (!grammar.setAxiom(axiom)) {
            cout << "Try again (format: <S>): ";
            getline(cin, axiom);
        }
    }

    // Input production rules
    {
        int count;
        cout << "\nEnter the number of production rules: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }
        cin.ignore();

        for (int i = 0; i < count; ++i) {
            Rule rule;
            cout << "\nEnter rule " << (i + 1) << " (format: <S>->a<B>): ";
            getline(cin, rule.leftHandSide);
            
            // Find the arrow
            size_t arrowPos = rule.leftHandSide.find("->");
            if (arrowPos != string::npos) {
                rule.rightHandSide = rule.leftHandSide.substr(arrowPos + 2);
                rule.leftHandSide = rule.leftHandSide.substr(0, arrowPos);
            }

            while (!grammar.addRule(rule)) {
                cout << "Try again (format: <S>->a<B>): ";
                getline(cin, rule.leftHandSide);
                arrowPos = rule.leftHandSide.find("->");
                if (arrowPos != string::npos) {
                    rule.rightHandSide = rule.leftHandSide.substr(arrowPos + 2);
                    rule.leftHandSide = rule.leftHandSide.substr(0, arrowPos);
                }
            }
        }
    }

    // Generate words
    {
        int maxLength;
        cout << "\nEnter maximum word length for generation: ";
        cin >> maxLength;
        while (maxLength <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> maxLength;
        }

        vector<string> words = grammar.generateWords(maxLength);
        cout << "\nGenerated terminal words:\n";
        for (const auto& word : words) {
            cout << "  " << word << endl;
        }
    }

    grammar.display();
}

/**
 * Interactive menu for finite state automaton
 */
void automatonDemo() {
    FiniteStateAutomaton automaton;
    
    cout << "\n========== FINITE STATE AUTOMATON BUILDER ==========\n";

    // Input alphabet
    {
        int count;
        cout << "\nEnter the number of alphabet symbols: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }

        for (int i = 0; i < count; ++i) {
            char symbol;
            cout << "Enter symbol " << (i + 1) << ": ";
            cin >> symbol;
            while (!automaton.addAlphabetSymbol(symbol)) {
                cout << "Symbol already exists. Try again: ";
                cin >> symbol;
            }
        }
    }

    // Input states
    {
        int count;
        cout << "\nEnter the number of states: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }
        cin.ignore();

        for (int i = 0; i < count; ++i) {
            string state;
            cout << "Enter state " << (i + 1) << " (format: <q0>): ";
            getline(cin, state);
            while (!automaton.addState(state)) {
                cout << "Try again (format: <q0>): ";
                getline(cin, state);
            }
        }
    }

    // Set initial state
    {
        string state;
        cout << "\nEnter the initial state: ";
        cin.ignore();
        getline(cin, state);
        while (!automaton.setInitialState(state)) {
            cout << "Try again: ";
            getline(cin, state);
        }
    }

    // Set final states
    {
        int count;
        cout << "\nEnter the number of final states: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }
        cin.ignore();

        for (int i = 0; i < count; ++i) {
            string state;
            cout << "Enter final state " << (i + 1) << ": ";
            getline(cin, state);
            while (!automaton.addFinalState(state)) {
                cout << "Try again: ";
                getline(cin, state);
            }
        }
    }

    // Input transitions
    {
        int count;
        cout << "\nEnter the number of transitions: ";
        cin >> count;
        while (count <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin >> count;
        }
        cin.ignore();

        for (int i = 0; i < count; ++i) {
            Transition transition;
            string transStr;
            cout << "Enter transition " << (i + 1) << " (format: <q0>,a,<q1>): ";
            getline(cin, transStr);

            // Parse: <state1>,symbol,<state2>
            size_t comma1 = transStr.find(',');
            size_t comma2 = transStr.find(',', comma1 + 1);

            if (comma1 == string::npos || comma2 == string::npos) {
                cout << "Invalid format. Try again: ";
                i--;
                continue;
            }

            transition.fromState = transStr.substr(0, comma1);
            transition.inputSymbol = transStr[comma1 + 1];
            transition.toState = transStr.substr(comma2 + 1);

            while (!automaton.addTransition(transition)) {
                cout << "Try again (format: <q0>,a,<q1>): ";
                getline(cin, transStr);
                comma1 = transStr.find(',');
                comma2 = transStr.find(',', comma1 + 1);
                if (comma1 != string::npos && comma2 != string::npos) {
                    transition.fromState = transStr.substr(0, comma1);
                    transition.inputSymbol = transStr[comma1 + 1];
                    transition.toState = transStr.substr(comma2 + 1);
                }
            }
        }
    }

    automaton.display();

    // Test words
    {
        string testWord;
        cout << "\nEnter a word to test (or press Enter to skip): ";
        cin.ignore();
        getline(cin, testWord);
        
        if (!testWord.empty()) {
            if (automaton.acceptsWord(testWord)) {
                cout << "✓ The word '" << testWord << "' is ACCEPTED." << endl;
            } else {
                cout << "✗ The word '" << testWord << "' is REJECTED." << endl;
            }
        }
    }
}

/**
 * Main menu
 */
int main() {
    int choice;

    cout << "\n╔════════════════════════════════════════════╗";
    cout << "\n║    AUTOMATA THEORY - Interactive Tool      ║";
    cout << "\n║  (Context-Free Grammar & Finite Automata)  ║";
    cout << "\n╚════════════════════════════════════════════╝\n";

    cout << "Select a demo:\n";
    cout << "  1. Context-Free Grammar Builder\n";
    cout << "  2. Finite State Automaton Builder\n";
    cout << "  3. Exit\n";
    cout << "\nEnter your choice (1-3): ";
    cin >> choice;

    switch (choice) {
        case 1:
            grammarDemo();
            break;
        case 2:
            automatonDemo();
            break;
        case 3:
            cout << "Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please run the program again.\n";
    }

    return 0;
}
