#pragma once
#include "Card.h"
using namespace std;

class CardThree : public Card
{
public:
	CardThree(const CellPosition& pos);
	virtual ~CardThree();
	virtual void Draw(Output* pOut) const;
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);
	virtual void ReadCardParameters(Grid* pGrid);
	void CancelAction();
};

