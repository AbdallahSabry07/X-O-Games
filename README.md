# XO (Tic-Tac-Toe) Games 
## Faculty of Computing and Artificial Intelligence, Cairo University (FCAI-CU)
### Supervised by: Dr. Mohamed El-Ramly &nbsp;&nbsp;&nbsp; Year 2026-2027

---

## Made by

|  | Name | ID | Lab |
|---|------|----|-----|
| 1 | Abdallah Sabry Mohammed Ahmad  **(Team Leader)**| 20250382 | S29,30 |
| 2 | Fayrouz Ibrahim Ali Ahmed | 20250473 | S29,30 |
| 3 | Nada Ibrahim Abdelnabi | 20250700 | S29,30 |
| 4 | Kareem Ahmed Taha Ismael  | 20250480 | S1,2 |

---
|  | Name | Game |
|---|------|-----|
| 1 | Abdallah Sabry Mohammed Ahmad | #1 SUS, #2 Four-in-a-row |
| 2 | Fayrouz Ibrahim Ali Ahmed     | #3 5x5 Tic-Tac-Toe, #4 Word Tic-Tac-Toe (dic.txt) |
| 3 | Nada Ibrahim Abdelnabi        | #5 Misère Tic-Tac-Toe, #6 Diamond Tic-Tac-Toe |
| 4 | Kareem Ahmed Taha Ismael      | #7 4x4 Tic-Tac-Toe, #8 Pyramid Tic-Tac-Toe |


## About

It's a project consisting of 11 games: 8 done individually (two games each) and 3 done as a group, with the whole team participating.

the goal of this project is to apply OOP principles specifically inheritance, abstraction, and polymorphism and to practice using the C++ STL and smart pointers.

launcher menu (Console Version)
``` bash
==============================
Welcome to the FCAI Tic-Tac-Toe Game hub!
Pick a game from below:
==============================
------------------------------
~~(3x3) GAMES~~
------------------------------
1. XO Game (3x3)
2. Numerical Tic-Tac-Toe (3x3)
3. Memory Tic-Tac-Toe (3x3)
4. SUS (3x3)
5. Misere Tic-Tac-Toe (3x3)
6. Word Tic-Tac-Toe (3x3)
7. To be added (group game)
------------------------------
~~(4x4) & (5x5) GAMES~~
------------------------------
8. 4x4 Tic-Tac-Toe
9. 5x5 Tic-Tac-Toe
10. Diamond Tic-Tac-Toe (5x5)
------------------------------
~~COMPLEX-CELL GAMES~~
------------------------------
11. Four-in-a-row (6x7)
12. Pyramid Tic-Tac-Toe
13. Infinity Tic-Tac-Toe
------------------------------
0. Exit
------------------------------
Choose a game:
```

## Project Files

### Library files

1. `BoardGame_Framework.h`

### Data / Resource files

1. `dic.txt`

### Class Declaration files

1. `diamond.h`
2. `FiveByFiveTTT.h`
3. `FourInARow.h`
4. `FourxFourTTT.h`
5. `MemoryBoard.h`
6. `MemoryUI.h`
7. `misere.h`
8. `NumericalBoard.h`
9. `NumericalUI.h`
10. `pyramid.h`
11. `SUS.h`
12. `word.h`
13. `XO_Game.h`

### Class Implementation files

1. `diamond.cpp`
2. `FiveByFiveTTT.cpp`
3. `FourInARow.cpp`
4. `FourxFourTTT.cpp`
5. `MemoryBoard.cpp`
6. `MemoryUI.cpp`
7. `misere.cpp`
8. `NumericalBoard.cpp`
9. `NumericalUI.cpp`
10. `pyramid.cpp`
11. `SUS.cpp`
12. `word.cpp`
13. `XO_Game.cpp`

### App file for (Console version)

1.`main.cpp`

### GUI files

1. `Theme.h`
2. `GameScreen.h`
3. `BoardScreen.h`
4. `Adapters.h`
5. `AdapterHelpers.h`
6. `Adapter_XO.h`
7. `Adapter_Word.h`
8. `Adapter_SUS.h`
9. `Adapter_Pyramid.h`
10. `Adapter_Numerical.h`
11. `Adapter_Misere.h`
12. `Adapter_Memory.h`
13. `Adapter_Infinity.h`
14. `Adapter_FourInARow.h`
15. `Adapter_FourByFour.h`
16. `Adapter_FiveByFive.h`
17. `Adapter_Diamond.h`

---

## Development Environment Requirements

- C++ Standard: C++17 or higher
- Compiler Kit: a compatible 64-bit compiler
- CMake: 3.19 or higher

---

## How to Build and Run

### Console version steps (if using MinGW)
1. Open the Terminal or PowerShell
2. Open folder `vole` in Terminal
3. Copy and Paste this command

```PowerShell
g++ -g main.cpp diamond.cpp FiveByFiveTTT.cpp FourInARow.cpp FourxFourTTT.cpp MemoryBoard.cpp MemoryUI.cpp misere.cpp NumericalBoard.cpp NumericalUI.cpp pyramid.cpp SUS.cpp word.cpp XO_Game.cpp -o Games.exe
./Games.exe
```

5. Run it

### GUI version steps (Windows):



---

## Links

- GitHub repository: `https://github.com/AbdallahSabry07/X-O-Games`
- PDF file: `https://docs.google.com/document/d/1_jMy8bV4ppA-9AoYoCNUe9gapR43XNmtGsI8xFoCbQo/edit?usp=sharing`
- Video: `...........................`



Abdallah :  #1 SUS, #2 Four-in-a-row
Fayrouz :   #3 5x5 Tic-Tac-Toe, #4 Word Tic-Tac-Toe (dic.txt)
Kareem :    #5 Misère Tic-Tac-Toe, #6 Diamond Tic-Tac-Toe
Nada :      #7 4x4 Tic-Tac-Toe, #8 Pyramid Tic-Tac-Toe
