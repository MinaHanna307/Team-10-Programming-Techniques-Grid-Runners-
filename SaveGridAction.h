#pragma once
#include "Action.h"
#include "Elevator.h"
#include "Card.h"
#include "CellPosition.h"
#include "Grid.h"
#include <fstream>
#include <string>
#include <iostream>
#include <filesystem>
using namespace std;

class SaveGridAction : public Action
{
	string path; // Path to save the grid file
	bool Canceled; // Flag to indicate if the action was canceled
public:
	SaveGridAction(ApplicationManager *pApp); // A Constructor
	virtual void ReadActionParameters();	  // Reads SaveGridAction action parameters (file name)
	virtual void Execute();					  // Saves the whole grid to a file
	virtual void CancelAction();			  // Cancels the action and sets the Canceled flag
	virtual ~SaveGridAction();				  // A Virtual Destructor
};

