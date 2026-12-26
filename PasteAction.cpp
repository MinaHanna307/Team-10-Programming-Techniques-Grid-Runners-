#include "PasteAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardFour.h"
#include "CardThree.h"

PasteAction::PasteAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer

}

PasteAction::~PasteAction()
{
}
//Complete the function with all Card validation
void PasteAction::getValidCell(CellPosition& pos)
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
			pGrid->PrintErrorMessage(" Paste Card is canceled ");
			pos = CellPosition(-1, -1);
			return;
		}
		//General Validation
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Can not paste a card off the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;


		}
		//Validating the chosen cell is not an Elevator cell
		if (pGrid->HasElevator(pos))
		{
			pGrid->PrintErrorMessage("Error: Cell has an elevator can not paste on it! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		if (pGrid->HasCard(pos))
		{
			pGrid->PrintErrorMessage("Error: Cell has a card can not paste on it! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		//Validating the Chosen Cell is not an empty cell
		
		valid = true;
	}




}

void PasteAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

	if (CopyAction::CardNumber == 0) {
		pOut->PrintMessage("No card is copied in the first place. Copy a card then paste....");
			return;
	}
	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	pOut->PrintMessage("Click on the Cell to paste");

	CellPosition pos;
	getValidCell(pos);
	Card* pCard = NULL; // will point to the card object type
	switch (CopyAction::CardNumber)
	{
	case 1:
		pCard = new CardOne(pos, true);
		break;
		// A- Add the remaining cases
	case 2:
		pCard = new CardTwo(pos, true);
		break;
	case 3:
		pCard = new CardThree(pos, true);
		break;
	case 4:
		pCard = new CardFour(pos, true);
		break;
	case 5:
		pCard = new CardFive(pos, true);
		break;
	case 6:
		pCard = new CardSix(pos, true);
		break;
	}
	pCard->ReadCardParameters(pGrid);
	pGrid->AddObjectToCell(pCard);
	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)

	pOut->PrintMessage("Card " + to_string(CopyAction::CardNumber) + " is Pasted ");

}
void PasteAction::CancelAction() const {
	
};