#include "CopyAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardFour.h"
#include "CardThree.h"

int CopyAction::CardNumber = 0;
int CopyAction::CardValue = -1;

CopyAction::CopyAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
	
}

CopyAction::~CopyAction()
{
}
//Complete the function with all Card validation
void CopyAction::getValidCell(CellPosition& pos)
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

void CopyAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	pOut->PrintMessage("Click on the Card to copy");
	
	CellPosition pos;
	getValidCell(pos);
	if (pos.IsValidCell()) {
		CardNumber = pGrid->HasCard(pos)->getCardNum();
		if (CardNumber == 1 || CardNumber == 2 || CardNumber == 5 || CardNumber == 6) {
			SetCardValue(pGrid->HasCard(pos)->GetCardParameters());
		}
		// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)

		pOut->PrintMessage("Card " + to_string(CardNumber) + " is copied ");
	}
}
void CopyAction::SetCardValue(int cv) {
	CardValue = cv;
}
void CopyAction::SetCardNumber(int cn) {
	CardNumber = cn;
}
void CopyAction::CancelAction() const {
	CardNumber = 0;
	CardValue = -1;

};