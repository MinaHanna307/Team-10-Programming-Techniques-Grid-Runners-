#pragma once

#include "Action.h"

class EditCardAction : public Action
{
	// [Action Parameters]
	int cardNumber;            // 1- the card number
	CellPosition cardPosition; // 2- cell position of the card

	// Note: These parameters should be read in ReadActionParameters()

public:
	EditCardAction(ApplicationManager* pApp); // A Constructor

	virtual void ReadActionParameters(); // Reads EditCardAction action parameters (cardNumber, cardPosition)
	void getValidCell(CellPosition& pos);
	virtual void Execute(); //Edits Card Object of the specific Card Number
							// and Reads the Parameters of This Card Number (if any)
							// then Sets this Card Object to GameObject Pointer of its Cell
	virtual void CancelAction();
	virtual ~EditCardAction(); // A Virtual Destructor
};
