#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos)
{

}

CardThree::~CardThree()
{
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 3. Click to continue ...");
    
    pGrid->GetCurrentPlayer()->SetTurnCount(-2);
    
    pGrid->PrintErrorMessage("Card 3 executed: Player Can't move for two turns ");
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