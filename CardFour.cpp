#include "CardFour.h"

CardFour::CardFour(const CellPosition& pos) : Card(pos)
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
   /* int temp_turn = pGrid->GetCurrentPlayer()->GetTurnCount();        //Set the player turn count the same as before to make his wallet recharges
    pGrid->GetCurrentPlayer()->SetTurnCount(temp_turn-1);               // in the same time as the other players
    if (pGrid->GetCurrentPlayer()->GetTurnCount()== -1) {               // I don't know if we should implement this or not    
        pGrid->GetCurrentPlayer()->SetTurnCount(3);                 
        int temp_wall =pGrid->GetCurrentPlayer()->GetWallet();
        pGrid->GetCurrentPlayer()->SetWallet(temp_wall-100);
    }*/                                                                 //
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