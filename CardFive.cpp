#include "CardFive.h"

CardFive::CardFive(const CellPosition& pos, bool copy) : Card(pos, copy)
{
	CardFive::stepCount = 0;
}

CardFive::~CardFive()
{
}

void CardFive::Draw(Output* pOut) const {
	pOut->DrawCell(position, 5);
}

void CardFive::Apply(Grid* pGrid, Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
    int current = pPlayer->GetCell()->GetCellPosition().GetCellNum();
	int newCellNum = current + stepCount;
    CellPosition newPos(newCellNum);
	pGrid->UpdatePlayerCell(pPlayer, newPos);
    pPlayer->IncStepCount(stepCount);
    pGrid->PrintErrorMessage("Card 5 executed: Player " + to_string(pGrid->GetCurrentPlayernum()) + " moved " +to_string(stepCount) +" forward");

}

void CardFive::Save(ofstream& OutFile) {
	OutFile << "5" << " " << position.GetCellNum() << " " << stepCount << endl;
}

void CardFive::Load(ifstream& InFile) {
	InFile >> stepCount;
}

void CardFive::ReadCardParameters(Grid* pGrid) {
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    if (!copied) {
        pOut->PrintMessage("New CardFive: Enter amount of steps to move the landing player forward...");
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
        } while (stepCount <= 0 || stepCount > (99 - pos));
    }
    else {
        stepCount = CopyAction::GetCardValue();
    }
    pOut->ClearStatusBar();
}

void CardFive::CancelAction()
{
    stepCount = 0;
}
int CardFive::getCardNum() const
{
    return 5;
}
int CardFive::GetCardParameters() const 
{
    return stepCount;
};
