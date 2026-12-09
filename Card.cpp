#include "Card.h"

int Card::CardCounter = 0; // Initialize the static counter

Card::Card(const CellPosition & pos) : GameObject(pos)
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

