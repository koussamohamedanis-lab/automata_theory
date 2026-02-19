# Automata Theory - Interactive Tool

A professional C++ implementation for working with **Context-Free Grammars** and **Finite State Automata**.

## Features

### Context-Free Grammar (CFG) Builder
- Define terminal symbols (alphabet)
- Define non-terminals with proper format validation
- Set axiom (start symbol)
- Create and validate production rules
- Generate terminal words up to a specified length
- Full validation of grammar rules

### Finite State Automaton (FSA) Builder
- Define alphabet symbols
- Define states with proper format validation
- Set initial state
- Designate final/accepting states
- Create state transitions
- Test if words are accepted by the automaton

## Project Structure

```
automata-theory/
├── src/
│   ├── main.cpp           # Interactive menu and demos
│   ├── alphabet.cpp       # Alphabet implementation
│   ├── grammar.cpp        # Grammar implementation
│   └── automaton.cpp      # Finite state automaton implementation
├── include/
│   ├── alphabet.h         # Alphabet header
│   ├── grammar.h          # Grammar header
│   └── automaton.h        # Automaton header
├── CMakeLists.txt         # Build configuration
├── README.md              # This file
└── .gitignore            # Git ignore rules
```

## Build Instructions

### Prerequisites
- CMake 3.10 or higher
- C++17 compatible compiler (Visual Studio, GCC, Clang)

### On Windows (Visual Studio)
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
.\Release\automata_theory.exe
```

### On Linux/macOS
```bash
mkdir build
cd build
cmake ..
make
./automata_theory
```

## Usage

The program presents an interactive menu with two options:

### 1. Context-Free Grammar Builder

Follow the prompts to:
1. Enter terminal symbols (alphabet)
2. Enter non-terminals in format `<Symbol>`
3. Specify the axiom (start symbol) in format `<Symbol>`
4. Define production rules in format `<LHS>->RHS`
5. Generate words up to a maximum length

**Example:**
```
Alphabet: a, b
Non-terminals: <S>, <B>
Axiom: <S>
Rules:
  <S> -> a<B>
  <S> -> b
  <B> -> a<S>
  <B> -> b
```

### 2. Finite State Automaton Builder

Follow the prompts to:
1. Enter alphabet symbols
2. Define states in format `<q#>`
3. Specify the initial state
4. Designate final/accepting states
5. Create transitions in format `<state>,symbol,<state>`
6. Test if words are accepted

**Example:**
```
Alphabet: a, b
States: <q0>, <q1>, <q2>
Initial state: <q0>
Final states: <q2>
Transitions:
  <q0>,a,<q1>
  <q1>,b,<q2>
```

## Code Quality Features

✓ Object-oriented design with proper encapsulation  
✓ Comprehensive input validation  
✓ Detailed error handling and user feedback  
✓ Well-documented code with Doxygen-style comments  
✓ No global variables or code duplication  
✓ Efficient algorithms for state management  
✓ Professional naming conventions  

## Class Overview

### Alphabet
Manages a collection of unique terminal symbols with efficient lookup.

**Methods:**
- `addSymbol(char)` - Add a symbol
- `containsSymbol(char)` - Check if symbol exists
- `getSymbols()` - Get all symbols
- `display()` - Print alphabet

### Grammar
Implements context-free grammar with validation and word generation.

**Key Methods:**
- `addTerminal(char)` - Add terminal symbol
- `addNonTerminal(string)` - Add non-terminal
- `setAxiom(string)` - Set start symbol
- `addRule(Rule)` - Add production rule
- `generateWords(int)` - Generate terminal words
- `display()` - Print grammar

### FiniteStateAutomaton
Implements DFA with acceptance testing.

**Key Methods:**
- `addState(string)` - Add state
- `setInitialState(string)` - Set start state
- `addFinalState(string)` - Add accepting state
- `addTransition(Transition)` - Add transition
- `acceptsWord(string)` - Test word acceptance
- `display()` - Print automaton

## Format Requirements

- **Non-terminals/States:** Must be enclosed in angle brackets, e.g., `<S>`, `<q0>`
- **Production Rules:** Format `<LHS>->RHS` where RHS can contain terminals, non-terminals, or be empty (epsilon)
- **Transitions:** Format `<state>,symbol,<state>`
- **Symbols:** Single characters

## Author

Refactored from student exercises into professional-grade code following best practices.

## License

MIT License - See LICENSE file for details

## Contributing

Issues and pull requests are welcome. Please ensure code follows the existing style and includes proper documentation.
