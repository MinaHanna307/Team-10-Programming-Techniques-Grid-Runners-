#include "EditCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"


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
			return;
		}
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Can not edit a card off the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;


		}
		if (pGrid->HasCard(pos) == nullptr) {
			pGrid->PrintErrorMessage("Error: Can not edit a cell with no card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;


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
	CellPosition pos = pIn->GetCellClicked(); //Getting the Cellposition from users click

	pGrid->PrintErrorMessage("Click on the Card to edit");
	EditCardAction::getValidCell(pos);

	if (pos.IsValidCell()) {
		cardPosition = pos;
		pOut->PrintMessage("What Card do you want to turn it to ");
		int check = pIn->GetInteger(pOut);
		if (check > 0 && check < 14) cardNumber = check;
		else
		{
			bool valid = true;
			while (valid) {
				pGrid->PrintErrorMessage("Enter a valid number 1:13");
				int check2 = pIn->GetInteger(pOut);
				if (check2 > 0 && check2 < 14) {
					cardNumber = check2;
					valid = false;
				}
			}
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
	EditCardAction::ReadActionParameters();
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card* pCard = NULL; // will point to the card object type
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
	default:
		pGrid->PrintErrorMessage("Card is Uneditable");

		return;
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
