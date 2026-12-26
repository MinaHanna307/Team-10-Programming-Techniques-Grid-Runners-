#include "CardFour.h"

CardFour::CardFour(const CellPosition& pos, bool copy) : Card(pos, copy)
{

}

CardFour::~CardFour()
{
}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 4. Click to continue ...");

    int temp =pGrid->GetCurrentPlayernum();
    pGrid->SetCurrentPlayernum(temp - 1);
                                                                 //
    pGrid->PrintErrorMessage("Card 4 executed: Player is granted another turn ");
}
void CardFour::Draw(Output* pOut) const {
    pOut->DrawCell(position, 4);
};
void CardFour::Save(ofstream& OutFile)
{
    OutFile << "4" << " " << position.GetCellNum() << endl;

}
void CardFour::Load(ifstream& InFile)
{

}
void CardFour::ReadCardParameters(Grid* pGrid) {}
int CardFour::getCardNum() const
{
    return 4;
}
int CardFour::GetCardParameters() const
{
    return -1;
};