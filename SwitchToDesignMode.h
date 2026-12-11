#pragma once
#include "Action.h"
#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"

class SwitchToDesignModeAction :public Action {

public:
	SwitchToDesignModeAction(ApplicationManager* pApp); // A Constructor

	void Execute();
	virtual ~SwitchToDesignModeAction(); // A Virtual Destructor
	virtual void ReadActionParameters();
};