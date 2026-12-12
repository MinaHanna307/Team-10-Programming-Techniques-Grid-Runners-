#pragma once
#include "Action.h"
#include "CellPosition.h"
#include "Grid.h"
#include <fstream>
#include <string>
#include <iostream>
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"

class OpenGridAction : public Action
{
	string path; // Path to open the grid file
	bool Canceled; // Flag to indicate if the action was canceled
public:
	OpenGridAction(ApplicationManager* pApp); // Constructor
	virtual void ReadActionParameters(); // Reads the file name for opening the grid
	virtual void Execute(); // Opens the grid from the specified file
	virtual void CancelAction(); // Cancels the action and sets the Canceled flag
	virtual ~OpenGridAction(); // Virtual Destructor
};

