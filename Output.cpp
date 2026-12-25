#include "Output.h"
#include "Input.h"

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1366; 
	UI.height = 700; 
	UI.wx = 0;
	UI.wy = 0;

	UI.CellWidth = (UI.width / NumHorizontalCells) - 1;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	
	UI.MsgColor = WHITE;
	UI.PlayerInfoColor = LIGHTBLUE;

	UI.ToolBarColor = DARKSLATEGRAY;
	UI.StatusBarColor = SADDLEBROWN; 

	UI.GridLineColor = LIMEGREEN;

	UI.CellColor_NoCard1 = LIMEGREEN;
	UI.CellColor_NoCard2 = FORESTGREEN;

	UI.CellNumFont = 12;
	UI.CellNumColor = WHITESMOKE;

	UI.CellColor_HasCard = WHITESMOKE;
	UI.CardNumFont = 24;
	UI.CardNumColor = DARKKHAKI;

	

	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight-5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = SPRINGGREEN;
	UI.PlayerColors[1] = DEEPPINK;
	UI.PlayerColors[2] = GOLD;
	UI.PlayerColors[3] = DODGERBLUE;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy); 
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{ 
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

//TODO 
int Output::GetCellStartX(const CellPosition & cellPos) const//Calculate cells most left x
{
	int x=(cellPos.HCell()*UI.CellWidth);
	return x;
}

//TODO  
int Output::GetCellStartY(const CellPosition & cellPos) const 
{
	int y= (cellPos.VCell() * UI.CellHeight)+UI.ToolBarHeight; //Calculate cells upper y
	return y;
}

//TODO 
void Output::DrawCardNumber(const CellPosition & cellPos, int cardNum) const
{
	
	int x = GetCellStartX(cellPos);
	int y = GetCellStartY(cellPos);
	pWind->SetPen(UI.CardNumColor);//Number's color
	pWind->SetFont(UI.CardNumFont, PLAIN, MODERN, "Poppins");//Number's font
	if (cardNum >= 10) { pWind->DrawInteger(x + (UI.CellWidth / 2) - 10, y + (UI.CellHeight / 4)+5, cardNum); }
else pWind->DrawInteger(x + (UI.CellWidth / 2)-5, y + (UI.CellHeight / 4)+5, cardNum);//Drawing the number in the middle of the cell
	
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//TODO 
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];
	
	MenuItemImages[ITM_EXIT_DESIGN] = "images\\exit_icon.jpg";//Adding every Image to the array
	MenuItemImages[ITM_ELEVATOR] = "images\\add_portal.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Menu_SaveGrid.jpg";
	MenuItemImages[ITM_LOAD_GRID] = "images\\Menu_LoadGrid.jpg";
	MenuItemImages[ITM_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\Menu_Edit_Card.jpg";
	MenuItemImages[ITM_COPY] = "images\\Menu_Copy.jpg";
	MenuItemImages[ITM_CUT] = "images\\Menu_Cut.jpg";
	MenuItemImages[ITM_PASTE] = "images\\Menu_Paste.jpg";
	MenuItemImages[ITM_DELETE_OBJECT] = "images\\Menu_Delete_Object.jpg";
	MenuItemImages[ITM_CANCEL] = "images\\Menu_Cancel.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	
	for(int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

//TODO 
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];
	
	MenuItemImages[ITM_EXIT_PLAY] = "images\\exit_icon.jpg";
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\To_Design.jpg"; //Add every image to the array
	MenuItemImages[ITM_DICE] = "images\\dice_icon.jpg";
	MenuItemImages[ITM_INPUT_DICE_VALUE] = "images\\enter_dice_icon.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\play_add_icon.jpg";

	for(int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight); 

}

void Output::PrintMessage(string msg) const	
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");   
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//TODO
void Output::PrintPlayersInfo(int PIndex, int coins, int steps, int turn)
{
	if (PIndex == 0) {
		pWind->SetBrush(UI.ToolBarColor);
		pWind->SetPen(UI.ToolBarColor);
		pWind->DrawRectangle(UI.width - 500, 0, UI.width, 52);
	}
	if (PIndex == turn)
	{
		pWind->SetPen(UI.PlayerColors[turn]);
	}
	else
	{
		pWind->SetPen(UI.PlayerInfoColor);
	}
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	string pIndex = to_string(PIndex);
	string Coins = "P" + pIndex + ":" + to_string(coins) + " Coins";
	string Steps = "P" + pIndex + ":" + to_string(steps) + " Steps";
	string Current = "Current Turn: P" + to_string(turn);
	pWind->DrawString(UI.width - 450 + 110 * PIndex, 0, Coins);
	pWind->DrawString(UI.width - 450 + 110 * PIndex, 18, Steps);
	pWind->SetPen(UI.PlayerColors[turn]);
	pWind->DrawString(UI.width - 450, 36, Current);
}

void Output::printWinner(int PIndex)
{
	pWind->SetBrush(UI.ToolBarColor);
	pWind->SetPen(UI.ToolBarColor);
	pWind->DrawRectangle(UI.width - 500, 0, UI.width, 52);
	pWind->SetPen(UI.PlayerColors[PIndex]);
	pWind->DrawRectangle((UI.width/2) - 200, (UI.height / 2) - 200, (UI.width / 2) + 200, (UI.height / 2) + 200);
	pWind->SetBrush(UI.PlayerColors[PIndex]);
	pWind->DrawCircle((UI.width / 2), (UI.height / 2), 100);
	pWind->SetFont(32, BOLD, BY_NAME, "Consolas");
	string pIndex = to_string(PIndex);
	string Winner = "P" + pIndex + " is the Winner!";
	pWind->DrawString((UI.width / 2) - 125, (UI.height / 2) + 134, Winner);
}

void Output::DrawCell(const CellPosition& cellPos, int cardNum) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1 || cellNum == 1 || cellNum == 99)
	{
		if (cellNum % 2)
			pWind->SetBrush(UI.CellColor_NoCard1);
		else
			pWind->SetBrush(UI.CellColor_NoCard2);
	}

	else
		pWind->SetBrush(UI.CellColor_HasCard);

	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	//TODO uncomment the code
	if (cardNum != -1 && cellNum != 1 && cellNum!= 99)
		DrawCardNumber(cellPos, cardNum);
	
}
//TODO DrawPlayer as small circle 
void Output::DrawPlayer(const CellPosition & cellPos, int playerNum, color playerColor) const
{
	int x = GetCellStartX(cellPos);
	int y = GetCellStartY(cellPos);

	pWind->SetBrush(playerColor); //Sets the color of the inner circle -MH
	pWind->SetPen(playerColor, 1);//Sets the color of the border -MH
	pWind->DrawCircle(x + (playerNum % 2) * (UI.CellWidth / 6) + (UI.CellWidth / 6), y + (playerNum / 2) * (UI.CellHeight / 3) + (UI.CellHeight / 3), 7); //Draw players

}

//TODO DrawElevator using an image 
void Output::DrawElevator(const CellPosition & elevCell) const
{
	int y = elevCell.VCell(); //Get the the row of the cell
	if (y < 8 && y > 0 ) {    //Elevator can't be on row 0 and 8
		int sx = GetCellStartX(elevCell);  //The cell's x and y
		int sy= GetCellStartY(elevCell);
		int cellNum = elevCell.GetCellNum();
		int cellStartX = GetCellStartX(elevCell);
		int cellStartY = GetCellStartY(elevCell);
		if(cellNum % 2)
		pWind->DrawImage("images\\portal_light_tile.jpg", sx, sy, UI.CellWidth, UI.CellHeight);
		else 
			pWind->DrawImage("images\\portal_dark_tile.jpg", sx, sy, UI.CellWidth, UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	}
}

Output::~Output()
{
	delete pWind;
}
