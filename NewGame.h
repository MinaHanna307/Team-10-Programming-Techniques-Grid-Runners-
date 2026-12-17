#pragma once
#include "Action.h"
#include "Player.h"
#include "Grid.h"
class NewGame : public Action
{
public:
	NewGame(ApplicationManager* pApp); // A Constructor

	void Execute();
	virtual ~NewGame(); // A Virtual Destructor
	virtual void ReadActionParameters();
};

