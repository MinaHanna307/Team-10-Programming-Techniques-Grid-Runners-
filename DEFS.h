#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
//TODO 
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action (replaces Ladder)
	EXIT,			// Exit Application
	LOAD_GRID,		// Load Grid from file
	SAVE_GRID,		// Save Grid to file
	ADD_CARD,		// Add Program Card Action (Cards 1 - 13)
	EDIT_CARD,		// Edit Card
	COPY,			// Copy Selected Cell
	CUT,			// Cut Selected Cell
	PASTE,			// Paste Selected Cell
	CANCEL,			// Cancel Selected Cell
	DELETE_OBJECT,	//Delets Game Object
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode

	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice
	INPUT_DICE_VALUE,// Input Dice Value Action
	NEW_GAME,		// Start New Game
	TO_DESIGN_MODE,	// Switch back to Design Mode

	// [3] Navigation / Click Areas
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};
enum ObjectType {
	ELEVATOR,
	CARD,


};
#endif
