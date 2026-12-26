#include "OpenGridAction.h"

OpenGridAction::OpenGridAction(ApplicationManager* pApp) : Action(pApp)
{
	path = ""; // Initialize the path to an empty string
	Canceled = false;
}

void OpenGridAction::ReadActionParameters() {
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// Prompt the user to enter a file name for opening the grid
	pOut->PrintMessage("Enter the file name to open the grid (without extension): ");
	if (pIn->GetUserAction() == CANCEL) {
		pOut->ClearStatusBar();
		CancelAction();
		return;
	}
	string fileName = pIn->GetSrting(pOut);
	// Append .txt extension to the file name
	fileName += ".txt";
	string path = "SavedGrids/" + fileName;
	OpenGridAction::path = path; // Store the path for use in Execute()
	pOut->ClearStatusBar();
	Canceled = false; // Reset the Canceled flag for the next action
}

void OpenGridAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	ReadActionParameters();
	if (Canceled) {
		pOut->PrintMessage("Action canceled. Grid not opened.");
		return;
	}
	ifstream InFile(path);
	if (!InFile) {
		pGrid->PrintErrorMessage("Error: Could not open file for reading. Please try again.");
		return;
	}
	pGrid->ClearGrid(); //clears the current grid before reading from the input file
	// Read the count of elevators
	int elevatorCount;
	InFile >> elevatorCount;
	// Read elevator data
	for (int i = 0; i < elevatorCount; i++) {
		int posNum;
		InFile >> posNum;
		CellPosition pos(posNum);
		GameObject* elevator = new Elevator(pos);
		elevator->Load(InFile);
		pGrid->AddObjectToCell(elevator);
	}
	// Read card data
	int cardCount;
	InFile >> cardCount;
	for (int i = 0; i < cardCount; i++) {
		int CardNum, posNum;
		InFile >> CardNum;
		InFile >> posNum;
		CellPosition pos(posNum);
		GameObject* card;
		switch (CardNum) {
		case 1:
			card = new CardOne(pos,false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		case 2:
			card = new CardTwo(pos,false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		case 3:
			card = new CardThree(pos, false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		case 4:
			card = new CardFour(pos, false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		case 5:
			card = new CardFive(pos, false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		case 6:
			card = new CardSix(pos, false);
			card->Load(InFile);
			pGrid->AddObjectToCell(card);
			break;
		}
	}
	InFile.close();
	pOut->PrintMessage("Grid opened successfully from " + path);
	pOut->ClearStatusBar();
}

void OpenGridAction::CancelAction() {
	Canceled = true;
}

OpenGridAction::~OpenGridAction()
{
}
