# GridRunners — CMPG102 (Programming Techniques)

Cairo University — Faculty of Engineering, Computer Engineering Department

**Course:** CMPG102 (Fall 2026)

**Language:** C++ (with CMUgraphics GUI library)
## Contibutors
* https://github.com/osamanow
* https://github.com/minaashraf-1010
* https://github.com/MinaHanna307
## Overview

**GridRunners** is a two-mode, turn-based C++ board game built around object-oriented design principles, inheritance, polymorphism, and strict class encapsulation. Four players (**Player 0–3**) compete across a **9 × 11 grid** (99 cells, numbered `1` to `99` from bottom-left to top-right), navigating **Elevators** and **Program Cards** to reach cell `99` first while managing wallets, turns, and special mechanics.

The application operates in two GUI-driven modes (no console I/O):

* **Design Mode:** Build, edit, clear, save, and load grids containing Elevators and Program Cards.

* **Play Mode:** Run turn-based matches with dice rolling, wallet recharging, elevator networks, card effects, HUD updates, and end-of-round tie-breaking.

## Screenshots

### Design Mode (Blank Grid)

![Blank Design Mode Screen](<README assets/Blank_design_mode_screen.png>)

### Play Mode (Active Match & HUD)

![Play Mode Screen](<README assets/Play_mode_screen.png>)

### End-of-Game Victory Overlay

![Win Screen](<README assets/Win_screen.png>)

## Core OOP Architecture & Responsibilities

The codebase follows a **4-step action execution loop** driven by `ApplicationManager` (without modifying the Phase 2 `main` loop):

1. Retrieve the user's `ActionType` from `Input`.

2. Instantiate the corresponding `Action` subclass.

3. Execute the action (`ReadActionParameters()` followed by `Execute()`).

4. Refresh the GUI (`ApplicationManager::UpdateInterface()` → `Grid::UpdateInterface()`).

### Key Classes & Boundaries

* **`Input` & `Output`:** The **only** classes permitted to interact with the graphics library (`CMUgraphics`, expecting `.jpg` assets). All user clicks, text/integer prompts, toolbar drawing, status-bar messages, and object rendering flow through them.

* **`CellPosition`:** Encapsulates grid coordinates (`vCell` in `0..8`, `hCell` in `0..10`) and conversions to/from cell numbers (`1..99`), decoupled from pixel coordinates.

* **`Cell`:** Holds a `CellPosition` and a `GameObject*` occupying the cell (at most one game object per cell; multiple players may share a cell).

* **`Grid`:** Owns the 2D `CellList` (`Cell***`) and the 4 `Player*` entries. Acts as a strict boundary—no external class may access `CellList` directly or abuse getters to embed game logic inside `Grid`. Traversal helpers (such as `SaveAll`) delegate to virtual methods on `GameObject`.

* **`ApplicationManager`:** Coordinates `Input`, `Output`, and `Grid`, dispatches actions, and deletes completed action objects.

* **`Player`:** Tracks player index, step count (initial `0`), wallet (initial `100` coins), current `Cell*`, turn skip/ban states, cancelled-turn counters, and movement/recharge logic (`Move(...)`).

* **`GameObject` (Abstract Base):** Defines polymorphic operations (`Draw`, `Apply`, `Save`, `Read`, etc.) and points to its hosting `Cell`.

  * **`Elevator`:** Manages a dynamic network of connected exit cells (`targetElevatorsCells`) and group linking (`formElevatorsGroup()`).

  * **`Card`:** Base class for program cards, adding `ReadCardParameters()` alongside inherited virtual hooks.

* **`Action` (Abstract Base):** Base class for all toolbar operations (except Cancel), overriding `ReadActionParameters()` and `Execute()`.

### Design Constraints to Preserve

* Keep separate `.h` and `.cpp` files with clear naming, comments, and encapsulation.

* Prefer virtual functions and base-class pointers over `dynamic_cast` or type-switch logic outside the owning class.

* Avoid global variables; obtain instructor approval before introducing `friend` declarations.

* Deallocate all dynamically allocated memory on cleanup, mode switches, grid reloads, and exit.

## Game Rules & Mechanics

### Grid & Placement Rules

| Object Type | Allowed Cells | Forbidden / Constraints | 
| ----- | ----- | ----- | 
| **Elevator** | Rows 2–8 (Cells `12`–`88`) | Row 1, Row 9, Cell `1`, Cell `99`, occupied cells, duplicate elevators | 
| **Program Card** | Cells `2`–`98` | Cell `1`, Cell `99`, cells containing another card or elevator | 

### Play Mode Rules

* **Turn Order:** Player `0` → `1` → `2` → `3` (repeated).

* **HUD:** Top-right display shows all four players' steps, wallets, and active player highlight.

* **Movement & Wallet:**

  * Initial wallet: `100` coins; initial steps: `0`. A player with `0` coins cannot move until recharged.

  * **Wallet Recharge:** Every 4th turn (turns 4, 8, 12, …) converts the dice roll `t` into `10 * t` coins instead of moving.

  * **Cancelled Turns:** Skipped/banned turns still count toward recharge; if cancelled turns `>= 4`, award `30` coins every 4 turns.

* **Elevators:** Must connect to `1`–`4` other elevators. With `2+` exits, one is chosen at random on entry. **Downward Bypass Fee:** Players may optionally pay `20` coins (if affordable) to cancel a downward elevator move (counts as a cancelled turn).

* **End Game & Tie-Breaking:** Once any player reaches cell `99`, the remaining players finish the round. Winner is determined by: (1) highest coins, then (2) fewest steps.

### Program Cards (Full Specification)

* **Card 1:** Deduct a configured coin amount from the landing player's wallet.

* **Card 2:** Add a configured coin amount to the landing player's wallet.

* **Card 3:** Skip the landing player's next 2 execution turns (counts toward recharge).

* **Card 4:** Grant an immediate extra execution turn.

* **Card 5:** Move the landing player forward by a configured number of steps.

* **Card 6:** Move the landing player backward by a configured number of steps.

## Toolbar Actions

### Design Mode

* Add Elevator (with source/exit count/target validations)

* Add Card (card number, cell validation, parameters)

* Copy, Cut, and Paste Card *(Currently in demo/ not functional)*

* Edit Card

* Delete Game Object (including elevator connection/orphan cleanup)

* Save Grid & Open Grid (text format with two-pass elevator pointer linking on load)

* Switch to Play Mode

* Exit

### Play Mode

* Roll Dice (random `1`–`6`, ban check, prompts/waits)

* Input Dice Value (validate `1`–`6`, deduct `5 * t` coins, or fall back to Roll Dice if insufficient)

* New Game (shared reset helper restoring positions, steps, wallets, bans, ownership, and turn `0`)

* Switch to Design Mode (ends active session cleanly)

* Exit

## Grid Save/Load File Format

Grids are persisted as plain text files (overwrite on save; clear existing objects before loading):

```
<NumElevators>
<SourceCell> <NumConnected> <TargetCell1> [<TargetCell2> ...]
...
<NumCards>
<CardType> <Cell> [Parameters...]
...

```

Opening a grid uses a **two-pass load** so all `Elevator` instances exist before `targetElevatorsCells` pointers are linked.

## Project Structure & Deliverables

* `DEFS.h` / `UI_Info.h` — Shared enums, action types, toolbar icon slots, and UI dimensions.

* `CMUgraphicsLib/` & `images/` — Graphics library and `.jpg` toolbar/object assets.

* `*.h` / `*.cpp` — `Input`, `Output`, `CellPosition`, `Cell`, `Grid`, `Player`, `GameObject`, `Elevator`, `Card`, `Action`, derived cards/actions, and `ApplicationManager`.

* `ID.txt` — Team metadata (names, IDs, email).

* Sample Grids — At least three saved `.txt` grid files paired with matching GUI screenshots.

## Building & Running

1. Open the project solution/workspace in your C++ IDE (ensure `CMUgraphicsLib` is linked and `images/` is reachable from the working directory).

2. Verify Phase 1 I/O, `CellPosition`, `DEFS.h`, and `UI_Info.h` are integrated without `TestCode.cpp`'s standalone `main`.

3. Build in Debug/Release mode and run the executable; interact exclusively through the toolbar, grid clicks, and status bar.
