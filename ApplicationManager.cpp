#include "ApplicationManager.h"
#include "Grid.h"

// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"
#include "SaveGridAction.h"
#include "OpenGridAction.h"
#include "RollDiceAction.h"
#include "SwitchToDesignMode.h"
#include "SwitchToPlayMode.h"
#include "DeleteGameObjectAction.h"
#include "EditCardAction.h"
#include "InputDiceValue.h"
#include "NewGame.h"
#include "CopyAction.h"
#include "PasteAction.h"
#include "CutAction.h"

ApplicationManager::ApplicationManager()
{
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}
Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    Action* pAct = NULL;

    //TODO: Add a case for EACH Action type in the Design mode or Play mode, Do not add the "Cancel" action
    switch (ActType)
    {
	case EDIT_CARD:
	
    	pAct = new EditCardAction(this);
		break;

	case DELETE_OBJECT:
	
    	pAct = new DeleteGameObjectAction(this);
    	break;

	case ROLL_DICE:
		pAct = new RollDiceAction(this);
		break;

	case INPUT_DICE_VALUE:
        pAct = new InputDiceValue(this);	
        break;

	case NEW_GAME:
        pOut->CreatePlayModeToolBar();
        pAct = new NewGame(this);	
        break;

	case LOAD_GRID:
		pAct = new OpenGridAction(this);
		break;

	case SAVE_GRID:
		pAct = new SaveGridAction(this);
		break;

	case COPY:
        pAct = new CopyAction(this);
        break;

	case CUT:
        pAct = new CutAction(this);
        break;

	case PASTE:
        pAct = new PasteAction(this);
        break;

    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;
     case TO_PLAY_MODE:
    	pOut->CreatePlayModeToolBar();
     	pGrid->SetClipboard(NULL);
     	pAct = new SwitchToPlayModeAction(this);
     	break;

 	case TO_DESIGN_MODE:
    	pOut->CreateDesignModeToolBar();
     	pAct = new SwitchToDesignModeAction(this);
     	break;

    case EXIT:
        break;

    case STATUS:
        return;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}
