#include "Card.h"

int Card::CardCounter = 0; // Initialize the static counter

Card::Card(const CellPosition & pos,bool copy) : GameObject(pos),copied(copy)
{
    CardCounter++;   
}

Card::~Card()
{
    CardCounter--;
}

int Card::GetCardCount()
{
    return CardCounter;
}

