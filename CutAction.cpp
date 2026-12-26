#include "CutAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardFour.h"
#include "CardThree.h"


CutAction::CutAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer

}

CutAction::~CutAction()
{
}
//Complete the function with all Card validation
void CutAction::getValidCell(CellPosition& pos)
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
			pGrid->PrintErrorMessage(" Copy Card is canceled ");
			pos = CellPosition(-1, -1);
			return;
		}
		//General Validation
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Can not copy a card off the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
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
			pGrid->PrintErrorMessage("Error: Can not copy a cell with no card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}

		valid = true;
	}




}

void CutAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	pOut->PrintMessage("Click on the Card to cut");
	CellPosition pos;
	getValidCell(pos);
	
	if (pos.IsValidCell()) {
		CopyAction::SetCardNumber(pGrid->HasCard(pos)->getCardNum());
		if (CopyAction::GetCardNumber() == 1 || CopyAction::GetCardNumber() == 2 || CopyAction::GetCardNumber() == 5 || CopyAction::GetCardNumber() == 6) {
			CopyAction::SetCardValue(pGrid->HasCard(pos)->GetCardParameters());
		}
		// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)

		pOut->PrintMessage("Card " + to_string(CopyAction::GetCardNumber()) + " is cut ");
		pGrid->RemoveObjectFromCell(pos);
	}
	ActionType temp= pIn->GetUserAction();
	if (temp != PASTE) {
		Card* pCard = NULL; // will point to the card object type
		switch (CopyAction::GetCardNumber())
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

		pOut->PrintMessage("You didn't click paste. Cut card is canceled ");
		CopyAction::SetCardNumber(0) ;
		CopyAction::SetCardValue(-1);

	}
	else {
		pManager->ExecuteAction(temp);

	}
}

void CutAction::CancelAction() const {
	
};