#include "DeleteGameObjectAction.h"

#include "Input.h"
#include "Output.h"



DeleteGameObjectAction::DeleteGameObjectAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer

}

DeleteGameObjectAction::~DeleteGameObjectAction()
{
}
//Complete the function with all Card validation
void DeleteGameObjectAction::getValidCell(CellPosition& pos)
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
			pGrid->PrintErrorMessage(" Delete Object is canceled ");

			return;
		}
		//General Validation
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Can't delete an object off the Grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		//Validating that the cell has an object to be deleted 
		if (!(pGrid->HasCard(pos) || pGrid->HasElevator(pos))) {

			pGrid->PrintErrorMessage("Error: Cell must have an object! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
			valid = true;
	}


}
void DeleteGameObjectAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	

	// Choosing the Cell to delete the Object from
	pOut->PrintMessage("Select A cell");
	CellPosition pos (-1,-1);
	getValidCell(pos);
	
	if (pos.IsValidCell() ) { //Checking if the cell is correct (in case Cancel is chosen)
		Elevator* sourceCheck = pGrid->HasElevator(pos);
		if (sourceCheck) {
			sourceCheck->getTargetElevatorsCells();

		}

		pGrid->RemoveObjectFromCell(pos);//Removing the object
		pOut->PrintMessage("Object Deleted");
	}
}
 void DeleteGameObjectAction::ReadActionParameters() 
{
}
