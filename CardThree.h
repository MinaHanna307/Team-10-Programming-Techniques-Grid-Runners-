#pragma once

#include "Card.h"

// CardThree Summary: Forces the landing GridRunner to lose their next 2 execution turns.
class CardThree : public Card
{
   

public:
    CardThree(const CellPosition& pos, bool copy);
    virtual ~CardThree();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Draw(Output* pOut) const; // Osama Added This . "I don't know if this permissible".
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual int getCardNum() const;
    virtual int GetCardParameters() const override;


};
