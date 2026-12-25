#ifndef UI_INFO_H
#define UI_INFO_H

#include "CMUgraphicsLib\CMUgraphics.h"

// User Interface information file for GridRunners Mainframe.
// Contains layout parameters, grid dimensions, colors, and mode items.

#define NumHorizontalCells 11
#define NumVerticalCells 9
#define MaxPlayerCount 4

enum GUI_MODE		// Graphical user interface mode
{
	MODE_DESIGN,	// Design mode (startup mode)
	MODE_PLAY       // Play mode
};

//TODO 
enum DESIGN_MODE_ITEMS // Items of Design Mode
{

	ITM_EXIT_DESIGN,              // Exit Application
	ITM_ELEVATOR,
	ITM_SAVE_GRID,
	ITM_LOAD_GRID,
	ITM_CARD,
	ITM_EDIT_CARD,
	ITM_COPY,
	ITM_CUT,
	ITM_PASTE,
	ITM_CANCEL,
	ITM_DELETE_OBJECT,
	ITM_SWITCH_TO_PLAY_MODE,
	DESIGN_ITM_COUNT	// Number of items in Design Mode
};

//TODO 
enum PLAY_MODE_ITEMS // Items of Play Mode
{
	ITM_EXIT_PLAY,              // Exit Application
	ITM_SWITCH_TO_DESIGN_MODE,
	ITM_DICE,
	ITM_INPUT_DICE_VALUE,
	ITM_NEW_GAME,
	PLAY_ITM_COUNT		// Number of items in Play Mode
};

__declspec(selectany) // Prevent redefinition error

struct UI_Info	// User Interface Info
{
	GUI_MODE InterfaceMode;

	int	width, height,			// Window width and height
		wx , wy,				// Window starting coordinates
		StatusBarHeight,		// Status Bar Height
		ToolBarHeight,			// Tool Bar Height
		MenuItemWidth;			// Width of each item in toolbar menu
	
	int CellHeight;				// Height of 1 CELL
	int CellWidth;				// Width of 1 CELL
	
	color MsgColor;				// Messages color (statusbar)
	color PlayerInfoColor;		// Players' Info color (toolbar right)

	color CellColor_HasCard;	// Cell color if it has a program card
	color CellColor_NoCard1;		// Cell color if empty
	color CellColor_NoCard2;
	color ToolBarColor;			// Toolbar background color
	color StatusBarColor;		// Statusbar background color

	color GridLineColor;		// Color of mainframe grid lines

	int CellNumFont;			// Font size of cell numbers
	color CellNumColor;			// Cell number color

	int CardNumFont;			// Font size of program card numbers
	color CardNumColor;			// Program card number color

	int ElevatorXOffset;		// Horizontal space offset for elevator
	int ElevatorYOffset;		// Vertical space offset for elevator
	

	color PlayerColors[MaxPlayerCount];	//  colors for GridRunners 1 to 4

} UI ;

#endif
