#pragma once
#include "Card.h"
using namespace std;

class CardFour : public Card
{
public:
	CardFour(const CellPosition& pos);
	virtual ~CardFour();
	virtual void Draw(Output* pOut) const;
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);
	virtual void ReadCardParameters(Grid* pGrid);
	void CancelAction();
};

