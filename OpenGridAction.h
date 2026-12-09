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
public:
	OpenGridAction(ApplicationManager* pApp); // Constructor
	virtual void ReadActionParameters(); // Reads the file name for opening the grid
	virtual void Execute(); // Opens the grid from the specified file
	virtual ~OpenGridAction(); // Virtual Destructor
};

