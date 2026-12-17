#include "Grid.h"
#include "InputDiceValue.h"
#include "Player.h" 

InputDiceValue::InputDiceValue(ApplicationManager* pApp) : Action(pApp), diceValue(0), rollDiceAction(pApp)
{}

void InputDiceValue::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Enter a dice value or press Cancel to cancel:");
	int inputvalue = pIn->GetInteger(pOut);// This will read an integer from the user and store it in diceValue

    ActionType actType = pIn->GetUserAction();
    if (actType == CANCEL)
    {
        CancelAction();
        return;
    }

    if (inputvalue > 0 && inputvalue <= 6)
    {
        diceValue = inputvalue;
    }

    else
    {
        pOut->PrintMessage("Invalid dice value. Please enter a value between 1 and 6.");
        ReadActionParameters();
	}
    
}

void InputDiceValue::Execute()
{
    Grid* pGrid = pManager->GetGrid();
    Player* pPlayer = pGrid->GetCurrentPlayer();

    if ( (diceValue*5) <= pPlayer->GetCoins() )
    {
        pPlayer->SetCoins(pPlayer->GetCoins() - (diceValue*5));
		pPlayer->Move(pGrid, diceValue);
        CellPosition cellposition = pPlayer->GetCell()->GetCellPosition();
        cellposition.AddCellNum(diceValue);
        pGrid->UpdatePlayerCell(pPlayer, cellposition);
        pGrid->AdvanceCurrentPlayer();
    }
    else
    {
        Output* pOut = pGrid->GetOutput();
        pOut->PrintMessage("You don't have enough coins.");
        rollDiceAction.Execute();

	}

}

void InputDiceValue::CancelAction()
{


}