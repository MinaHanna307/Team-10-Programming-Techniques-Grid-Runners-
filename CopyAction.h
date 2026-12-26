#pragma once

#include "Action.h"
#include "PasteAction.h"
#include "CutAction.h"
#include "Card.h"
// Base class for all possible actions (actions are icons of the toolbar)
class CopyAction: public Action
{
	 static int CardNumber;
	 static int CardValue;
public:

	CopyAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============
	
	void getValidCell(CellPosition& pos);
	void Execute() ;  // Executes action (code depends on action type so virtual)
	void ReadActionParameters() {};
	static void SetCardValue(int cv);
	static void SetCardNumber(int cn);
	static int GetCardValue() { return CardValue; }
	static int GetCardNumber() { return CardNumber; }
	virtual void CancelAction() const;
	virtual ~CopyAction();  // Virtual Destructor
	friend PasteAction;
	
	friend Card;
};

