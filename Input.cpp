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

			switch (ClickedItemOrder)
			{
			
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;			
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

	return cellPos;
}
