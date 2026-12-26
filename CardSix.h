#pragma once
#include "Card.h"
using namespace std;

class CardSix : public Card
{
	int stepCount;
public:
	CardSix(const CellPosition& pos, bool copy);
	virtual ~CardSix();
	virtual void Draw(Output* pOut) const;
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);
	virtual void ReadCardParameters(Grid* pGrid);
	void CancelAction();
	virtual int getCardNum() const;
	virtual int GetCardParameters() const override;
};

