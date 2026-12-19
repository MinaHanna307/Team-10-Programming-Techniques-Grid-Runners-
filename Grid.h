#pragma once

#include <fstream>
using namespace std;

#include "UI_Info.h"
#include "DEFS.h"
#include "Input.h"
#include "Output.h"
#include "CellPosition.h"

class Cell;
class GameObject;
class Elevator;
class Card;
class Player;

enum ObjectType
{
    ELEVATOR,
    CARD
};

class Grid
{
    Output* pOut;
    Input* pIn;

    Cell* CellList[NumVerticalCells][NumHorizontalCells];
    Player* PlayerList[MaxPlayerCount];
    int currPlayerNumber;

    Card* Clipboard;
    bool endGame;
    bool reachedGoal;
    int winnerCoins;
	int winnerSteps;
	int winnerPlayerNum;
    int NumOfWinners;
	Player* Winners[MaxPlayerCount];
public:
    Grid(Input * pIn, Output * pOut);

    // Adding/Removing GameObjects
    Cell* AddObjectToCell(GameObject * pNewObject);
    void RemoveObjectFromCell(const CellPosition & pos);
    void UpdatePlayerCell(Player * player, const CellPosition & newPosition);

    // Setters & Getters
    Input* GetInput() const;
    Output* GetOutput() const;

    void SetClipboard(Card * card);
    Card* GetClipboard() const;

    void SetEndGame(bool endGame);
    bool GetEndGame() const;

    void SetreachedGoal(bool reachedgoal);
    bool GetreachedGoal();

    ///TODO: add any needed setter/getter "EXCEPT" ANY setters or getters of "CellList" or "PlayerList" (Forbidden for class Responsibilities)

    void AdvanceCurrentPlayer();
    Player* GetCurrentPlayer() const;
   
    int GetCurrentPlayernum()const;
    void SetCurrentPlayernum(int );
    void AddWinner(Player* pPlayer);
    void displayWinner();
	Cell* GetCellFromPosition(CellPosition position) const; // Gets a Pointer to the Cell in the passed "position"

    
    // Search Operations
    Elevator* HasElevator(const CellPosition& pos) const;	// Checks if CellPosition has an Elevator. Returns pointer if Elevator, or NULL if not
    Card* HasCard(const CellPosition& pos) const;           // Checks if CellPosition has a Card. Returns pointer if Card, or NULL if not
    Elevator* GetNextElevator(const CellPosition& position); // Gets a Pointer to the first elevator after the passed "position"

    // File Persistence Delegation (No encapsulation breach)
    void SaveAll(ofstream & OutFile, ObjectType ObT) ;
    void ClearGrid();

    // ========= User Interface Functions =========

    void UpdateInterface() const;		// It Updates the Grid according to the last state of the game
                                        // In Design mode, it draws all cells/cards THEN all Elevators THEN all players
                                        // In Play mode, it only draws the player's info on the right side of the toolbar
                                        // Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
                                        //       and the cards/Elevators positions do NOT change already in Play Mode
	void resetInterface() const;        // Clears the status bar, and redraws the grid area
    void PrintErrorMessage(string msg); // Prints an error message on statusbar, Waits for mouse click then clears statusbar
                                        // We added this function once here because it is used many times by other classes
    ~Grid(); // A destructor for any needed deallcations
};
