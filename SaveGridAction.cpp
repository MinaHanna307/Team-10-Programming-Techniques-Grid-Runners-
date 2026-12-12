#include "SaveGridAction.h"

SaveGridAction::SaveGridAction(ApplicationManager* pApp) : Action(pApp)
{
	path = ""; // Initialize the path to an empty string
	Canceled = false;
}

void SaveGridAction::ReadActionParameters() {
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// Prompt the user to enter a file name for saving the grid
	pOut->PrintMessage("Enter the file name to save the grid (without extension): ");
	string fileName = pIn->GetSrting(pOut);
	if (pIn->GetUserAction() == CANCEL) {
		pOut->ClearStatusBar();
		CancelAction();
		return;
	}
	// Append .txt extension to the file name
	fileName += ".txt";
	string path = "SavedGrids/" + fileName;
	SaveGridAction::path = path; // Store the path for use in Execute()
	pOut->ClearStatusBar();
	Canceled = false; // Reset the Canceled flag for the next action
}

void SaveGridAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	ReadActionParameters();
	if (Canceled) {
		pOut->PrintMessage("Action canceled. Grid not saved.");
		return;
	}
	ofstream OutFile(path);
	if (!OutFile) {
		pGrid->PrintErrorMessage("Error: Could not open file for writing. Please try again.");
		return;
	}
	OutFile << Elevator::getElevatorCount() << endl; // Save the counts of elevators and cards
	pGrid->SaveAll(OutFile, ELEVATOR);
	OutFile << endl << Card::GetCardCount() << endl;
	pGrid->SaveAll(OutFile, CARD);

	OutFile.close();
	pOut->PrintMessage("Grid saved successfully to " + path);
	// Clear status bar after saving
	pOut->ClearStatusBar();
}

void SaveGridAction::CancelAction() {
	Canceled = true;
}

SaveGridAction::~SaveGridAction()
{

}
