#pragma once

#include "Card.h"

// CardTwo Summary: Add bonus Coins into the landing GridRunner 's wallet.
class CardTwo : public Card
{
    int walletAmount; // Amount of coins to decrease

public:
    CardTwo(const CellPosition& pos, bool copy);
    virtual ~CardTwo();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Draw(Output* pOut) const; // Osama Added This . "I don't know if this permissible". Permissable isa -Mina
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual int getCardNum() const;
    virtual int GetCardParameters() const override;


};
