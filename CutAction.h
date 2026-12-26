#pragma once

#include "Action.h"
#include "PasteAction.h"
#include "Card.h"
// Base class for all possible actions (actions are icons of the toolbar)
class CutAction : public Action
{
	
public:

	CutAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	void getValidCell(CellPosition& pos);
	void Execute();  // Executes action (code depends on action type so virtual)
	void ReadActionParameters() {};
	virtual void CancelAction() const;
	virtual ~CutAction();  // Virtual Destructor
	friend PasteAction;
	friend Card;
};

