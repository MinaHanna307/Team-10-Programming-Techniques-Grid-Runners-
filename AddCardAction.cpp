#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"


AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer

}

AddCardAction::~AddCardAction()
{
}
//Complete the function with all Card validation
void AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	bool valid = false;
	while (!valid)
	{
		
		ActionType actType = pIn->GetUserAction();
		pos = pIn->GetCellClicked();
		if (actType == CANCEL)
		{
			CancelAction();
			pGrid->PrintErrorMessage(" Add Card is canceled ");
			return;
		}
		//General Validation
		if (!pos.IsValidCell() ) {
			pGrid->PrintErrorMessage("Error: Can't add a card off the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		//The Validation of Cell Restiction Rule : Card can not be placed in cells 1 and 99
		if (pos.GetCellNum() == 1 || pos.GetCellNum() == 99) { 
			pGrid->PrintErrorMessage("Error: Card can't be in cells 1 or 99! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		//The Validation of Empty Cell: Can't add a card to a cell that already has a card or an elevator
		if (pGrid->HasCard(pos) || pGrid->HasElevator(pos)) {
			pGrid->PrintErrorMessage("Error: Cell is not empty! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		valid = true;

	}


}
void AddCardAction::ReadActionParameters() 
{	

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces
	
		Grid* pGrid = pManager->GetGrid();
		Output* pOut = pGrid->GetOutput();
		Input* pIn = pGrid->GetInput();

	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
		pOut->PrintMessage("Select a Cell");
		CellPosition pos ; //Getting the Cellposition from users click
		
		AddCardAction::getValidCell(pos);
	
	// 3- Read a correct "cardNumber" parameter and set its data member
		if (pos.IsValidCell()) { //Checking if the cell is correct (in case Cancel is chosen)
			cardPosition = pos;
			pOut->PrintMessage("Enter Card Number");
			bool valid = false;
			while (!valid)
			{
				ActionType actType = pIn->GetUserAction();
				if (actType == CANCEL)
				{
					CancelAction();
					pGrid->PrintErrorMessage(" Add Elevator is canceled ");

					return;
				}
				cardNumber = pIn->GetInteger(pOut);
				if (cardNumber < 1 || cardNumber > 6)
				{
					pGrid->PrintErrorMessage("Error: Card number must be between 1 and 6! Enter a valid number Or Cancel the action by pressing the Cancel Icon ...");
					continue;
				}

				valid = true;
			}
		}
	// 4- Clear status bar
		pOut->ClearStatusBar();
}

void AddCardAction::Execute() 
{

	
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	AddCardAction::ReadActionParameters();
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card * pCard = NULL; // will point to the card object type
	switch (cardNumber)
	{
	case 1:
		pCard = new CardOne(cardPosition,false);
		break;
		// A- Add the remaining cases
	case 2:	
		pCard = new CardTwo(cardPosition, false);
		break;
	case 3:
		pCard = new CardThree(cardPosition, false);
		break;
	case 4:
		pCard = new CardFour(cardPosition, false);
		break;
	case 5:
		pCard = new CardFive(cardPosition, false);
		break;
	case 6:
		pCard = new CardSix(cardPosition, false);
		break;
	}

	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
			Grid* pGrid = pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
			pCard->ReadCardParameters(pGrid);
		// C- Add the card object to the GameObject of its Cell:
			pGrid->AddObjectToCell(pCard);
		
	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

}
void AddCardAction::CancelAction() {
	cardNumber = 0;

}
