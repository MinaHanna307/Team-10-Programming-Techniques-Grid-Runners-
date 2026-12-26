#include "CardSix.h"

CardSix::CardSix(const CellPosition& pos, bool copy) : Card(pos, copy)
{
    CardSix::stepCount = 0;
}

CardSix::~CardSix()
{
}

void CardSix::Draw(Output* pOut) const {
    pOut->DrawCell(position, 6);
}

void CardSix::Apply(Grid* pGrid, Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
    int current = pPlayer->GetCell()->GetCellPosition().GetCellNum();
    int newCellNum = current - stepCount;
    CellPosition newPos(newCellNum);
    pGrid->UpdatePlayerCell(pPlayer, newPos);
    pPlayer->IncStepCount(stepCount);
    pGrid->PrintErrorMessage("Card 5 executed: Player " + to_string(pGrid->GetCurrentPlayernum()) + " moved " + to_string(stepCount) + " backward");

}

void CardSix::Save(ofstream& OutFile) {
    OutFile << "6" << " " << position.GetCellNum() << " " << stepCount << endl;
}

void CardSix::Load(ifstream& InFile) {
    InFile >> stepCount;
}

void CardSix::ReadCardParameters(Grid* pGrid) {
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    if(!copied){
    pOut->PrintMessage("New CardSix: Enter amount of steps to move the landing player backward...");
    int pos = position.GetCellNum();
    do {
        ActionType actType = pIn->GetUserAction();
        if (actType == CANCEL)
        {
            CancelAction();
            return;
        }
        pOut->PrintMessage("Invalid amount! Enter a positive integer value that doesn't move the player off the grid...");
        stepCount = pIn->GetInteger(pOut);
    } while (stepCount <= 0 || (pos - stepCount) <= 0);
}
else {
        stepCount = CopyAction::GetCardValue();
    }
    pOut->ClearStatusBar();
}

void CardSix::CancelAction()
{
    stepCount = 0;
}
int CardSix::getCardNum() const
{
    return 6;
}
int CardSix::GetCardParameters() const
{
    return stepCount;
};