#pragma once

#include "GameObject.h"
#include "Player.h"
#include "CopyAction.h"
// Base Abstract Class for all Program Cards (Card 1 to Card 13)
class Card : public GameObject
{
	static int CardCounter; // Static counter for the number of Card objects in the grid
protected:
	bool copied ;
public:
    Card(const CellPosition & pos,bool copied);
    virtual ~Card();
	static int GetCardCount(); // Returns the current number of Card objects in the grid
	virtual int getCardNum()const =0; // Returns the Card number as in its type (CardOne,CardTwo..)
	virtual void ReadCardParameters(Grid * pGrid)=0;
	virtual int GetCardParameters()const =0;
	virtual void Draw(Output* pOut) const =0;
	
};
