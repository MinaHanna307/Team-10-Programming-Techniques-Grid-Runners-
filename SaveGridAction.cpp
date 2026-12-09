#include "SaveGridAction.h"

SaveGridAction::SaveGridAction(ApplicationManager* pApp) : Action(pApp)
{

}

void SaveGridAction::ReadActionParameters() {
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// Prompt the user to enter a file name for saving the grid
	pOut->PrintMessage("Enter the file name to save the grid (without extension): ");
	string fileName = pIn->GetSrting(pOut);
	// Append .txt extension to the file name
	fileName += ".txt";
	string path = "SavedGrids/" + fileName;
	SaveGridAction::path = path; // Store the path for use in Execute()
	pOut->ClearStatusBar();
}

void SaveGridAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	ReadActionParameters();
	ofstream OutFile(path);
	if (!OutFile) {
		pGrid->PrintErrorMessage("Error: Could not open file for writing. Please try again.");
		return;
	}
	OutFile << Elevator::getElevatorCount() << endl; // Save the counts of elevators and cards
	for (int i = 0; i < Elevator::getElevatorCount(); i++) {
		pGrid->SaveAll(OutFile, ELEVATOR);
	}
	OutFile << endl << Card::GetCardCount() << endl;
	for (int i = 0; i < Card::GetCardCount(); i++) {
		pGrid->SaveAll(OutFile, CARD);
	}

	OutFile.close();
	pOut->PrintMessage("Grid saved successfully to " + path);
	// Clear status bar after saving
	pOut->ClearStatusBar();
}

SaveGridAction::~SaveGridAction()
{

}
