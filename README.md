# Video Game Leaderboard: Heap Sort vs. Merge Sort

COP3530 – Project 3B
Team Double Trouble: Brianna Joseph and Jason Cheung

## About

This is a C++ console program that creates 100,000 made-up players and ranks them by score using two sorting algorithms, Heap Sort and Merge Sort. Both run on the same data so we can compare how fast they are. Higher scores rank first, and if two players tie, the one with the lower ID goes first.

## What you need

- A C++17 compiler (like g++)
- A terminal or VS Code

No extra libraries or datasets are needed.

## How to run it

Clone the repo:

```bash
git clone https://github.com/JosephBrianna/Project-3b.git
cd Project-3b
```

Windows (PowerShell):

```powershell
g++ -std=c++17 -O2 "Project 3b.cpp" -o leaderboard.exe
.\leaderboard.exe
```

macOS / Linux:

```bash
g++ -std=c++17 -O2 "Project 3b.cpp" -o leaderboard
./leaderboard
```

## Menu

1. Show the top 10 players and compare sort times
2. Show the bottom 10 players and compare sort times
3. Compare sort times only
4. Exit

## How the comparison works

Each player has an ID, a name, and a score from 0 to 10,000. The data is generated with a fixed seed (42), so it's the same every run. Each algorithm sorts its own copy of the data, and we time only the sorting part in milliseconds. The program also checks that both results are sorted correctly and match each other. Times will vary a bit depending on your computer.

Both algorithms run in O(n log n) time. The main difference is memory: Heap Sort sorts in place and needs almost no extra space, while Merge Sort needs O(n) extra space for merging.

## Who did what

- **Brianna:** player data, data generation, ranking rules, menu, display, and putting the code together
- **Jason:** Heap Sort, Merge Sort, correctness testing, and timing comparison
- **Both:** testing, debugging, documentation, and the presentation
