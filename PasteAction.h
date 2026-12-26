#pragma once

#include "Action.h"
// Base class for all possible actions (actions are icons of the toolbar)
class PasteAction : public Action
{
	
public:

	PasteAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	void getValidCell(CellPosition& pos);
	void Execute();  // Executes action (code depends on action type so virtual)
	void ReadActionParameters() {};
	virtual void CancelAction() const;
	virtual ~PasteAction();  // Virtual Destructor

};

