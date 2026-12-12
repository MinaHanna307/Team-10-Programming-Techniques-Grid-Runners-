#pragma once
#include "Card.h"
using namespace std;

class CardFive: public Card
{
	int stepCount;
public:
	CardFive(const CellPosition& pos);
	virtual ~CardFive();
	virtual void Draw(Output* pOut) const;
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);
	virtual void ReadCardParameters(Grid* pGrid);
	virtual int getCardNum() const;
	void CancelAction();
};

