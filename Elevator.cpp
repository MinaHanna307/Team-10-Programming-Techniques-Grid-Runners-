#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

int Elevator::ElevatorCount = 0; // Initialize the static counter
int Elevator::GroupCount = 0; // Initialize the static counter for elevator groups
Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
	groupNo = 0; // Initialize group number to 0 (no group assigned yet)
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
	ElevatorCount++;
} 

Elevator::~Elevator()
{
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        targetElevatorsCells[i] = nullptr;
	}
    delete [] targetElevatorsCells;
	ElevatorCount--;
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
	GroupCount++; // Increment the group count for each new group formed
	Elevator::groupNo = GroupCount; // Assign the group number to the current elevator
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        Elevator* targetElevator = dynamic_cast<Elevator*>(targetElevatorsCells[i]->GetGameObject());
        if (targetElevator)
        {
			targetElevator->AddTargetElevatorCell(gameObjectCell); // Add the source elevator cell to the target elevator's list
			targetElevator->groupNo = groupNo; // Set the group number of the target elevator to match the source elevator's group number
            for (int j = 0; j < actualNumofConnectedElevators; j++)
            {
                if (targetElevator->gameObjectCell != targetElevatorsCells[j]) // Avoid adding itself
                {
                    targetElevator->AddTargetElevatorCell(targetElevatorsCells[j]);
                }
            }
		}
    }
}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // Check Elevator Rules in phase 1 Document 
    // 
    // == Here are some guideline steps (numbered below) to implement this function ==
    if (this->gameObjectCell != pPlayer->GetCell()) {
        return;
	}
    CellPosition previouspos = pPlayer->GetCell()->GetCellPosition();
    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click
	pGrid->PrintErrorMessage("You have reached an Elevator. Click to continue ...");
    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
    //  --> Randomly pick one connected exit elevator
    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
    //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
    //
    // Review the "pGrid" functions and decide which function can be used for that
    srand((int)time(NULL)); // time is for different seed each run
    int randomIndex = rand() % actualNumofConnectedElevators; // from 1 to 6 --> should change seed	
    
    if (targetElevatorsCells[randomIndex]->GetCellPosition().GetCellNum() < gameObjectCell->GetCellPosition().GetCellNum()) {

        while (true) {
            pOut->PrintMessage("You are moving downwards. You can pay 20 coins to bypass the fee. enter y/n... ");
            string ans = pIn->GetSrting(pOut);
            if (pPlayer->GetWallet() >= 20 && ans == "y") {
                pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                pGrid->PrintErrorMessage("You have paid 20 coins to bypass the fee. Click to continue ...");
                return;
            }
            else if (pPlayer->GetWallet() < 20) {
                pGrid->PrintErrorMessage("Not enough money! Moving downwards.Click to continue...");
                break;
            }
            else if (ans == "n") {
                pGrid->PrintErrorMessage("Moving downwards.Click to continue...");

                break;
            }

            else {
                pGrid->PrintErrorMessage("Enter valid value y/n...");
            }
        }
    }
	pGrid->UpdatePlayerCell(pPlayer, targetElevatorsCells[randomIndex]->GetCellPosition()); 
    
    // Draw the elevator again after player move  
    pOut->DrawElevator(previouspos);
    return;

}
void Elevator::Save(ofstream& OutFile)
{
    OutFile << gameObjectCell->GetCellPosition().GetCellNum() << " ";
    OutFile << actualNumofConnectedElevators << " ";
    for (int i = 0; i < actualNumofConnectedElevators; i++) {
        OutFile << targetElevatorsCells[i]->GetCellPosition().GetCellNum() << " ";
    }
	OutFile << endl;
}
void Elevator::Load(ifstream& InFile)
{

    if (InFile >> actualNumofConnectedElevators) {

        // Clean up any existing array before allocating a new one
        delete[] targetElevatorsCells;
        targetElevatorsCells = nullptr;

        if (actualNumofConnectedElevators > 0 && actualNumofConnectedElevators <= 4) {
            targetElevatorsCells = new Cell * [actualNumofConnectedElevators];

            for (int i = 0; i < actualNumofConnectedElevators; i++) {
                int targetCellNum = 0;
                if (InFile >> targetCellNum) {
					CellPosition targetPos = CellPosition::GetCellPositionFromNum(targetCellNum);
					targetElevatorsCells[i] = new Cell(targetPos);
                }
                else {
                    // Handle unexpected/corrupt file data early
                   break;
                }
            }
        }
    }
}
int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}
void Elevator::setActualNumofConnectedElevators(int n) {
    actualNumofConnectedElevators = n;
}

int Elevator::getElevatorCount()
{
    return ElevatorCount;
}

void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (actualNumofConnectedElevators < 4)
    {
        targetElevatorsCells[actualNumofConnectedElevators] = c;
        actualNumofConnectedElevators++;
	}
}
 Cell* * Elevator::getTargetElevatorsCells() const
{
    return targetElevatorsCells;
}

//TODO: Complete all other class functions
