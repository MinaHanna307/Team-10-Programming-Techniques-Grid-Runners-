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
		Elevator* elevatorCheck = pGrid->HasElevator(pos);
		
		if (elevatorCheck) {
			Cell** MTE = elevatorCheck->getTargetElevatorsCells(); //MTE --> Main Target Elevator cells
			int main_elev_num = elevatorCheck->getActualNumofConnectedElevators();
			for (int i = 0; i < main_elev_num; i++) //Disconnecting every target elevator from the deleted one 
			{
				Elevator* conn_elev = MTE[i]->HasElevator();
				if (conn_elev)
				{
					int conn_elev_num = conn_elev->getActualNumofConnectedElevators();
					Cell** CTE = conn_elev->getTargetElevatorsCells(); //CTE --> Connected Target Elevator cells
					for (int j = 0; j < conn_elev_num; j++)
					{
						if (elevatorCheck == CTE[j]->HasElevator()) 
						{
							//Sorting the target elevator cell array
							CTE[j] = CTE[conn_elev_num - 1];
							CTE[conn_elev_num - 1] = nullptr;
							conn_elev->setActualNumofConnectedElevators(conn_elev_num - 1);
							break;
						}

					}
				}

			}

			elevatorCheck->setActualNumofConnectedElevators(main_elev_num - 1);
			if (elevatorCheck->getActualNumofConnectedElevators() == 0) //If there are no elevators to connect to delete the elevator
			{
				Cell** MTE = elevatorCheck->getTargetElevatorsCells();
				Elevator* conn_elev = MTE[0]->HasElevator();
				if (conn_elev)
				{
					pGrid->RemoveObjectFromCell(conn_elev->GetPosition());
					MTE[0] = nullptr;
				}
			}
		}
			pGrid->RemoveObjectFromCell(pos);//Removing the object
			pOut->PrintMessage("Object Deleted");

	}
}
 void DeleteGameObjectAction::ReadActionParameters() 
{
}
