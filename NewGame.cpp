#include "NewGame.h"

NewGame::NewGame(ApplicationManager* pApp) : Action(pApp)
{}

NewGame::~NewGame()
{}

void NewGame::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	pGrid->SetEndGame(false);
	for (int i = 0; i < MaxPlayerCount; i++) {

		Player* temp = pGrid->GetCurrentPlayer();
		pGrid->UpdatePlayerCell(temp, 1);
		temp->SetWallet(100);
		temp->SetTurnCount(0);
		temp->SetStepCount(0);

		pGrid->AdvanceCurrentPlayer();
	}
	pGrid->SetCurrentPlayernum(0);
}

void NewGame::ReadActionParameters()
{}
