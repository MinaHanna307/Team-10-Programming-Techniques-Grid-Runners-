#include "CardTwo.h"

CardTwo::CardTwo(const CellPosition& pos, bool copy) : Card(pos, copy), walletAmount(0)
{

}

CardTwo::~CardTwo()
{
}

void CardTwo::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    if (!copied) {
        pOut->PrintMessage("New CardTwo: Enter amount of coins to add to landing player...");
        walletAmount = pIn->GetInteger(pOut);

        while (walletAmount <= 0)
        {
            pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
            walletAmount = pIn->GetInteger(pOut);
        }

        while (walletAmount > 100)
        {
            pOut->PrintMessage("Max amount! Enter a value less than 100...");
            walletAmount = pIn->GetInteger(pOut);
        }
    }
    else {
        walletAmount = CopyAction::GetCardValue();
    }
    pOut->ClearStatusBar();
}

void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet + walletAmount);
    pGrid->PrintErrorMessage("Card 2 executed: Added " + to_string(walletAmount) + " coins to your wallet.");
}
void CardTwo::Draw(Output* pOut) const {
    pOut->DrawCell(position, 2);
};
void CardTwo::Save(ofstream& OutFile)
{
    OutFile << "2" << " " << position.GetCellNum() << " " << walletAmount << endl;

}
void CardTwo::Load(ifstream& InFile)
{
    InFile >> walletAmount;
}
int CardTwo::getCardNum() const
{
    return 2;
}
int CardTwo::GetCardParameters() const 
{
    return walletAmount;
};