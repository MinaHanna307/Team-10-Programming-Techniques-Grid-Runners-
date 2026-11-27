#include "Input.h"
#include "Output.h"
#include <string>

Input::Input(window* pW) 
{
	pWind = pW;
}

void Input::GetPointClicked(int &x, int &y) const
{
	pWind->WaitMouseClick(x, y);
}

string Input::GetSrting(Output *pO) const 
{
	string Label;
	char Key;
	while(1)
	{
		pWind->WaitKeyPress(Key);
		if(Key == 27 )	// ESCAPE
			return "";	
		if(Key == 13 )	// ENTER
			return Label;
		if((Key == 8) && (Label.size() >= 1))	// BackSpace
			Label.resize(Label.size() - 1);			
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

int Input::GetInteger(Output *pO) const 
{
	string str = GetSrting(pO);
	if (str.empty())
		return 0;

	try {
		return std::stoi(str);
	}
	catch (...) {
		return 0;
	}
}

//TODO 
ActionType Input::GetUserAction() const
{	
	//Complete the function

	int x = -1, y = -1;
	GetPointClicked(x, y); 

	// Design Mode UI Handling
	if ( UI.InterfaceMode == MODE_DESIGN )	
	{
		if ( y >= 0 && y < UI.ToolBarHeight)
		{	
			int ClickedItemOrder = (x / UI.MenuItemWidth);
			
			//if (ClickedItemOrder >= DESIGN_ITM_COUNT) return EMPTY;
			
			switch (ClickedItemOrder)
			{
			
			case ITM_EXIT_DESIGN: return EXIT;
			case ITM_ELEVATOR: return ADD_ELEVATOR;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;		
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_LOAD_GRID: return LOAD_GRID;
			case ITM_CARD: return ADD_CARD;
			case ITM_EDIT_CARD: return EDIT_CARD;
			case ITM_COPY: return COPY;
			case ITM_CUT: return CUT;
			case ITM_PASTE: return PASTE;
			case ITM_DELETE_OBJECT: return DELETE_OBJECT;
			case ITM_CANCEL: return CANCEL;
			default: return EMPTY;
			
			}
		}

		if ( (y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;	
		}

		return STATUS;
	}
	// Play Mode UI Handling
	else	
	{
		if (y >= 0 && y < UI.ToolBarHeight) { //The click is at the toolbar

			int ClickedArea = x / UI.MenuItemWidth;
			switch (ClickedArea) {

			case ITM_EXIT_PLAY: return EXIT;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			case ITM_DICE:return ROLL_DICE;
			case ITM_INPUT_DICE_VALUE: return INPUT_DICE_VALUE;
			case ITM_NEW_GAME: return NEW_GAME;
			default: return EMPTY;
			}
		}
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight)) //The click is in the cells area
		{
			return GRID_AREA; 
		}
		return STATUS;
	}	
}

//TODO 
CellPosition Input::GetCellClicked() const
{
	int x, y;
	pWind->WaitMouseClick(x, y);

	CellPosition cellPos;
	//Complete the function
	
	if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight) && (x > 0 && x < UI.width)) {

		cellPos.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight);
		cellPos.SetHCell(x / UI.CellWidth);
	}
	else
		return CellPosition(-1, -1);
	return cellPos;
}
