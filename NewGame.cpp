#include "NewGame.h"

NewGame::NewGame(ApplicationManager* pApp) : Action(pApp)
{}

NewGame::~NewGame()
{}

void NewGame::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	pGrid->SetEndGame(false);
	pGrid->SetreachedGoal(false);
	pGrid->resetInterface();
	for (int i = 0; i < MaxPlayerCount; i++) {

		Player* temp = pGrid->GetCurrentPlayer();
		temp->ResetPlayer(pGrid);

		pGrid->AdvanceCurrentPlayer();
	}
	pGrid->SetCurrentPlayernum(0);
}

void NewGame::ReadActionParameters()
{}
