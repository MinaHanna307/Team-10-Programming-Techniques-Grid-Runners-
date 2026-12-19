#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("Game has ended. Click to continue ...");
		return;
	}

	// -- If not ended, do the following --:

	// 2- Generate a random number from 1 to 6 --> This step is done for you

	// 3- Get the "current" player from pGrid

	// 4- Move the currentPlayer using function Move of class player

	// 5- Advance the current player number of pGrid

	else
	{
		srand((int)time(NULL)); // time is for different seed each run
		int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed
		switch (diceNumber)
		{
		case 1:
			pOut->PrintMessage("Dice Rolled: 1.");
			break;
		case 2:
			pOut->PrintMessage("Dice Rolled: 2.");
			break;
		case 3:
			pOut->PrintMessage("Dice Rolled: 3.");
			break;
		case 4:
			pOut->PrintMessage("Dice Rolled: 4.");
			break;
		case 5: 
			pOut->PrintMessage("Dice Rolled: 5.");
			break;
		case 6:
			pOut->PrintMessage("Dice Rolled: 6.");
			break;
		}
		Player* p = pGrid->GetCurrentPlayer();
		p->Move(pGrid, diceNumber);
		pGrid->AdvanceCurrentPlayer();		
	}

	

	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

RollDiceAction::~RollDiceAction()
{
}
