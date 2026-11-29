# 🧠 Memory Challenge Game

A console-based Memory Matching Game built using **C++**. Test your memory by finding matching pairs of hidden cards!

## 🎮 Features

- Three difficulty levels: Easy, Medium, and Hard.
- Randomized card placement every game.
- Interactive console-based game board.
- Input validation to prevent invalid selections.
- Attempt counter and completion timer.
- Scoring system with time and attempt penalties.
- Replay option with the ability to change difficulty.

## 🕹️ Difficulty Levels

| Difficulty | Board Size | Total Cards | Pairs |
|---|---:|---:|---:|
| Easy | 4 × 4 | 16 | 8 |
| Medium | 4 × 5 | 20 | 10 |
| Hard | 6 × 6 | 36 | 18 |

## 🛠️ Concepts Used

- C++ Functions
- Arrays and Pointers
- Dynamic Memory Allocation (`new[]` and `delete[]`)
- Random Number Generation (`<random>`)
- STL Algorithms (`std::shuffle`)
- Input Validation (`stringstream`)
- Time Measurement (`<chrono>`)
- Formatted Output (`<iomanip>`)

## ⚙️ How to Run

Make sure you have a C++ compiler installed.

**Compile:**

```bash
clang++ -std=c++17 main.cpp -o memory-game
```

**Run:**

```bash
./memory-game
```

## 🎯 Objective

Find all matching pairs with as few attempts and as little time as possible. Challenge yourself by trying the harder difficulty levels!

---

**Built with C++ | A beginner-to-intermediate programming project**