#include "SwitchToDesignMode.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) :Action(pApp)
{

}

void SwitchToDesignModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->SetEndGame(true);
	pGrid->resetInterface();
	pGrid->PrintErrorMessage("Switched to Design Mode...");
	for (int i = 0; i < MaxPlayerCount; i++) {

		Player* temp = pGrid->GetCurrentPlayer();
		temp->ResetPlayer(pGrid);

		pGrid->AdvanceCurrentPlayer();

	}

}// Switches To Design Mode
SwitchToDesignModeAction:: ~SwitchToDesignModeAction()
{
}
void SwitchToDesignModeAction::ReadActionParameters()
{

}
