#pragma once

#include "Card.h"

// CardOne Summary: Deducts coins from the passing GridRunner's wallet.
class CardOne : public Card
{
    int walletAmount; // Amount of coins to decrease

public:
    CardOne(const CellPosition & pos,bool copy);
    virtual ~CardOne();

    virtual void ReadCardParameters(Grid * pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Draw(Output* pOut) const ; // Osama Added This . "I don't know if this permissible".
    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    virtual int getCardNum() const ; 
    virtual int GetCardParameters()const override;


};
