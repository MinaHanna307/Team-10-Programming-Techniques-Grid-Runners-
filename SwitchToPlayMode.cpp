#include "SwitchToplayMode.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) :Action(pApp)
{

}

void SwitchToPlayModeAction::Execute() 
{
	Grid* pGrid = pManager->GetGrid();
	pGrid->SetEndGame(false);
	pGrid->SetreachedGoal(false);
	for (int i = 0; i < MaxPlayerCount; i++) {
	
		Player* temp = pGrid->GetCurrentPlayer();
		temp->ResetPlayer(pGrid);

		pGrid->AdvanceCurrentPlayer();
	}
	pGrid->SetCurrentPlayernum(0);
	pGrid->PrintErrorMessage("Switched to Play Mode...");
}// Switches To Play Mode
SwitchToPlayModeAction:: ~SwitchToPlayModeAction() 
{
}
 void SwitchToPlayModeAction::ReadActionParameters()
{
}
