#include "SwitchToplayMode.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) :Action(pApp)
{

}

void SwitchToPlayModeAction::Execute() 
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
}// Switches To Play Mode
SwitchToPlayModeAction:: ~SwitchToPlayModeAction() 
{
}
 void SwitchToPlayModeAction::ReadActionParameters()
{
}
