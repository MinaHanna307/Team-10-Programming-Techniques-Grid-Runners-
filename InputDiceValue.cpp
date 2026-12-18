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

	pOut->PrintMessage("Enter a dice value:");
	int inputvalue = pIn->GetInteger(pOut);// This will read an integer from the user and store it in diceValue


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
    Output* pOut = pGrid->GetOutput();

    if (pPlayer->GetTurnCount() == 3)
    {
        pOut->PrintMessage("Can't input dice in fourth turn.");
        rollDiceAction.Execute();
        return;
    }

    else
    {
        ReadActionParameters();

        if ((diceValue * 5) <= pPlayer->GetCoins())
        {
            pPlayer->SetCoins(pPlayer->GetCoins() - (diceValue * 5));
            pPlayer->Move(pGrid, diceValue);
            pGrid->AdvanceCurrentPlayer();
        }
        else
        {
            pOut->PrintMessage("You don't have enough coins.");
            rollDiceAction.Execute();

        }

        pOut->ClearStatusBar();
    }

}

void InputDiceValue::CancelAction()
{


}