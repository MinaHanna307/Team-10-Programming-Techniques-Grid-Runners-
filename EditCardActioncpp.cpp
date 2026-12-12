#include "EditCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardFive.h"
#include "CardSix.h"

EditCardAction::EditCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer

}

EditCardAction::~EditCardAction()
{
}
//Complete the function with all Card validation
void EditCardAction::getValidCell(CellPosition& pos)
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
			pGrid->PrintErrorMessage(" Edit Card is canceled ");
			pos = CellPosition(-1, -1);
			return;
		}
		//General Validation
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Can not edit a card off the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;


		}
		//Validating the chosen cell is not an Elevator cell
		if (pGrid->HasElevator(pos)) 
		{
			pGrid->PrintErrorMessage("Error: Cell has an elevator not a card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		//Validating the Chosen Cell is not an empty cell
		if (pGrid->HasCard(pos) == nullptr && pGrid->HasElevator(pos) == nullptr) {
			pGrid->PrintErrorMessage("Error: Can not edit a cell with no card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		else {
			//Checking if cellcard is editable
			Card* check = pGrid->HasCard(pos);
			int num = check->getCardNum();
			if (num != 1 && num != 2 && num != 5 && num != 6) 
			{
				pGrid->PrintErrorMessage("Error: Card is uneditable! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
				continue;

			}
		}
		
		
		valid = true;
	}




}
void EditCardAction::ReadActionParameters()
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces

		Grid* pGrid = pManager->GetGrid();
		Output* pOut = pGrid->GetOutput();
		Input* pIn = pGrid->GetInput();

	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use EditCardAction::getValidCell()
		CellPosition pos (-1,-1); 
	
		EditCardAction::getValidCell(pos);

		if (pos.IsValidCell()) { //Checking if the cell is correct (in case Cancel is chosen)
			
			Card* check = pGrid->HasCard(pos);

			if (check)
			{
				cardNumber = check->getCardNum();
				cardPosition = pos;
			}
		}
	
	// 4- Clear status bar
	pOut->ClearStatusBar();
}

void EditCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	pGrid->PrintErrorMessage("Click on the Card to edit");
	EditCardAction::ReadActionParameters();
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card* pCard = NULL; // will point to the card object type
	if (cardPosition.IsValidCell()) { //Checking if the cell is correct (in case Cancel is chosen)
		switch (cardNumber)
		{
		case 1:
			pGrid->RemoveObjectFromCell(cardPosition);
			pCard = new CardOne(cardPosition);
			break;

			// A- Edit the remaining cases
		case 2:
			pGrid->RemoveObjectFromCell(cardPosition);
			pCard = new CardTwo(cardPosition);
			break;
		case 5:
			pGrid->RemoveObjectFromCell(cardPosition);
			pCard = new CardFive(cardPosition);
			break;

			
		case 6:
			pGrid->RemoveObjectFromCell(cardPosition);
			pCard = new CardSix(cardPosition);
			break;
		default: 
			return;
		}
	}
	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
		Grid* pGrid = pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
		pCard->ReadCardParameters(pGrid);
		// C- Edit the card object to the GameObject of its Cell:
		pGrid->AddObjectToCell(pCard);

	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the EditCardAction

}
