#include "SwitchToDesignMode.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) :Action(pApp)
{

}

void SwitchToDesignModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->SetEndGame(true);

	for (int i = 0; i < MaxPlayerCount; i++) {

		Player* temp = pGrid->GetCurrentPlayer();
		pGrid->UpdatePlayerCell(temp, 1);
		temp->SetWallet(100);
		temp->SetTurnCount(0);
		temp->SetStepCount(0);

		pGrid->AdvanceCurrentPlayer();

	}


}// Switches To Play Mode
SwitchToDesignModeAction:: ~SwitchToDesignModeAction()
{
}
void SwitchToDesignModeAction::ReadActionParameters()
{

}
