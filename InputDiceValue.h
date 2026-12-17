#pragma once
#include "Action.h"
#include "RollDiceAction.h"
class InputDiceValue : public Action
{
private:
	int diceValue; // The value of the dice to be set by the user
	RollDiceAction rollDiceAction; // object of the RollDiceAction to be executed after setting the dice value

public:
		InputDiceValue(ApplicationManager* pApp); // Constructor
		
		virtual void ReadActionParameters(); // Prompts user and reads Input value
		virtual void Execute(); // Validates inputs
		virtual void CancelAction();  //Cancel the Input Dice action.

};

