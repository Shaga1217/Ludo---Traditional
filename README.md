# 🎲 Ludo Game Simulation in C

## 📌 Project Overview
This project implements a **console-based Ludo game simulation** using the C programming language.  
The game models the classic Ludo gameplay where **four players**, each with **four pieces**, compete to move all their pieces from the base to home.

The implementation follows a **modular design**, separating data structures, game logic, and execution flow across multiple files to improve maintainability, readability, and extensibility.

---

## 🎯 Objectives
- Simulate core Ludo gameplay mechanics
- Apply structured programming concepts in C
- Use custom data structures for state management
- Demonstrate modular software design
- Implement round-based game progression and status reporting

---

## 🧠 Data Structures

### 🔹 Piece Structure
Represents an individual game piece.

**Attributes**
- `loc` – Current location (Base, Board, Homestraight, Home)
- `position` – Current board position
- `approach` – Entry value to home path
- `homestraight` – Position within home path
- `startingpoint` – Initial board entry point
- `total_dicevalue` – Total movement value accumulated
- `toss` – Movement direction (clockwise / counterclockwise)

---

### 🔹 Player Structure
Stores the state of each player.

**Attributes**
- `num_inbase` – Pieces remaining in base
- `num_inhome` – Pieces that reached home
- `num_inboard` – Pieces currently active on board
- `num_capture` – Capture count
- `count` – Consecutive six rolls
- `round` – Current player round

---

## ⚙️ Core Functionalities

| Function | Description |
|--------|-------------|
| `INITIALIZE_BASE()` | Places all pieces in base |
| `INITIALIZE_BOARD()` | Configures board starting points and approach values |
| `INITIALIZE_PLAYERS()` | Initializes player statistics |
| `PrintPieces()` | Displays piece identifiers |
| `rolldice()` | Generates random dice values (1–6) |
| `coin_toss()` | Determines movement direction |
| `capture_check()` | Validates capture events |
| `move_piece()` | Executes piece movement logic |
| `check_win_condition()` | Determines game winner |
| `summarising_round()` | Displays round summary |
| `main()` | Controls game lifecycle and loop |

---
