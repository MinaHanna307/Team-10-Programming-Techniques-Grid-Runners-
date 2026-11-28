#include "Input.h"
#include "Output.h"
#include <iostream>

// Main verification suite for GridRunners Phase 1 (Input, Output, CellPosition & UI)

int main()
{
	int x, y;

	Output * pOut = new Output();
	Input * pIn = pOut->CreateInput();

	pOut->PrintMessage("GridRunners Mainframe Initialized. Click anywhere to start Phase 1 verification.");
	pIn->GetPointClicked(x, y);

	// TEST 1: Grid & Toolbar Rendering
	pOut->PrintMessage("TEST 1: Mainframe Grid (9x11) & Toolbar rendered. Click to test Program Cards.");
	pIn->GetPointClicked(x, y);

	//TODO
	// TEST 2: Drawing Program Cards (Cards 1, 7, 8, 10, 13)
	CellPosition card_1(0, 0);   // at Node 89
	CellPosition card_7(1, 2);  // at Node 99
	CellPosition card_8(3, 7);  // at Node 63
	CellPosition card_10(6, 10);  // at Node 33
	CellPosition card_13(5, 8);  // at Node 99



	pOut->DrawCell(card_1, 1);   
	pOut->DrawCell(card_7, 7); 
	pOut->DrawCell(card_8, 8);
	pOut->DrawCell(card_10, 10);
	pOut->DrawCell(card_13, 13);
	

	pOut->PrintMessage("TEST 2: Program Cards 1, 7, 8, 10, 13 drawn. Click to test GridRunners (Players).");
	pIn->GetPointClicked(x, y);

	//TODO
	// TEST 3: Drawing 4 GridRunners
	CellPosition startNode(8, 0); // Cell 1
	pOut->DrawPlayer(startNode, 0, UI.PlayerColors[0]);
	pOut->DrawPlayer(startNode, 1, UI.PlayerColors[1]);
	pOut->DrawPlayer(startNode, 2, UI.PlayerColors[2]);
	pOut->DrawPlayer(startNode, 3, UI.PlayerColors[3]);
	

	pOut->PrintMessage("TEST 3: GridRunners P0..P3 drawn at Node 1. Click to test Elevators.");
	pIn->GetPointClicked(x, y);

	//TODO:complete the 4 elevators
	// TEST 4: Drawing 4 Elevators
	CellPosition elev1(5, 2); // Row index 5 (Valid: not row 0 or row 8)CellPosition elev1(5, 2);
	CellPosition elev2(2, 5);
	CellPosition elev3(7, 4);
	CellPosition elev4(3, 6);

	pOut->DrawElevator(elev1);
	pOut->DrawElevator(elev2);
	pOut->DrawElevator(elev3);
	pOut->DrawElevator(elev4);
	

	pOut->PrintMessage("TEST 4: Elevators drawn. Click to test GetInteger & GetCellClicked.");
	pIn->GetPointClicked(x, y);

	// TEST 5: Input - Integer & Cell Clicked
	pOut->PrintMessage("Enter Number of Coins in status bar and press ENTER:");
	int CoinsVal = pIn->GetInteger(pOut);
	pOut->PrintMessage("Entered Coins: " + std::to_string(CoinsVal) + " Coins. Click grid to test GetCellClicked.");
	pIn->GetPointClicked(x, y);

	
	CellPosition clickedCell = pIn->GetCellClicked();
	pOut->PrintMessage("Clicked Cell -> vCell: " + std::to_string(clickedCell.VCell()) + 
		", hCell: " + std::to_string(clickedCell.HCell()) + 
		", Node #: " + std::to_string(clickedCell.GetCellNum()) + ". Click for Action test.");
	pIn->GetPointClicked(x, y);

	//TODO
	// TEST 6: Action Loop
	ActionType ActType;
	do
	{
		ActType = pIn->GetUserAction();
		switch (ActType)
		{
		case EDIT_CARD:
			pOut->PrintMessage("Action: EDIT_CARD selected.");
			break;
		case DELETE_OBJECT:
			pOut->PrintMessage("Action: DELETE_OBJECT selected.");
			break;
		case ADD_CARD:
			pOut->PrintMessage("Action: ADD_CARD selected.");
			break;
		case TO_PLAY_MODE:
			pOut->PrintMessage("Action: TO_PLAY_MODE selected.");
			pOut->CreatePlayModeToolBar();
			pOut->PrintPlayersInfo("P0:100Coins  P1:100Coins  P2:100Coins  P3:100Coins");
			break;
		case ROLL_DICE:
			pOut->PrintMessage("Action: ROLL_DICE selected.");
			break;
		case INPUT_DICE_VALUE:
			pOut->PrintMessage("Action: INPUT_DICE_VALUE selected.");
			break;
		case NEW_GAME:
			pOut->PrintMessage("Action: NEW_GAME selected.");
			break;
		case LOAD_GRID:
			pOut->PrintMessage("Action: LOAD_GRID selected.");
			break;
		case SAVE_GRID:
			pOut->PrintMessage("Action: SAVE_GRID selected.");
			break;
		case TO_DESIGN_MODE:
			pOut->PrintMessage("Action: TO_DESIGN_MODE selected.");
			pOut->CreateDesignModeToolBar();
			break;
		case COPY:
			pOut->PrintMessage("Action: COPY selected.");
			
			break;
		case CUT:
			pOut->PrintMessage("Action: CUT selected.");
			
			break;
		case PASTE:
			pOut->PrintMessage("Action: PASTE selected.");
						break;
		case CANCEL:
			pOut->PrintMessage("Action: CANCEL selected.");
			
			break;
		case ADD_ELEVATOR:
			pOut->PrintMessage("Action: ADD_ELEVATOR selected.");
			break;
		case EXIT:
			break;
		default:
			pOut->PrintMessage("Action: GRID_AREA or STATUS clicked.");
			break;
		}
	} while (ActType != EXIT);

	pOut->PrintMessage("Verification complete. Exiting GridRunner Phase 1...");
	pIn->GetPointClicked(x, y);

	delete pIn;
	delete pOut;
	return 0;
}
