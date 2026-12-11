#pragma once

#include "Action.h"
#include "Card.h"
#include "Elevator.h"

class DeleteGameObjectAction : public Action
{
	
	
public:
	DeleteGameObjectAction(ApplicationManager* pApp); // A Constructor

	void getValidCell(CellPosition& pos);
	virtual void Execute(); 
	virtual void ReadActionParameters();
	
	virtual ~DeleteGameObjectAction(); // A Virtual Destructor
};

