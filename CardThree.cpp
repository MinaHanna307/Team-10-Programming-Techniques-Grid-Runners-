#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos, bool copy) : Card(pos, copy)
{

}

CardThree::~CardThree()
{
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pGrid->GetCurrentPlayer()->Getskipturn() < 1 && pGrid->GetCurrentPlayer()->Getpreiousskipturn()!=1 ) {
        pGrid->PrintErrorMessage("You have reached Card 3. Click to continue ...");

        pGrid->GetCurrentPlayer()->Setskipturn(2);

        pGrid->PrintErrorMessage("Card 3 executed: Player" + to_string(pGrid->GetCurrentPlayernum()) +" Can't move for two turns ");
    }
}
void CardThree::Draw(Output* pOut) const {
    pOut->DrawCell(position, 3);
};
void CardThree::Save(ofstream& OutFile)
{
    OutFile << "3" << " " << position.GetCellNum()  << endl;

}
void CardThree::Load(ifstream& InFile)
{
    
}
void CardThree::ReadCardParameters(Grid* pGrid) {}

int CardThree::getCardNum() const
{
    return 3;
}
int CardThree::GetCardParameters() const
{
    return -1;
};