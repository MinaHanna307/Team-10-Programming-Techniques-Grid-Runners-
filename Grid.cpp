#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardFive.h"
#include "CardSix.h"
#include "Player.h"

Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), endGame(false), reachedGoal(false)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }
    winnerCoins = 0;
    winnerSteps = 0;
    winnerPlayerNum = -1;
    NumOfWinners = 0;
    for (int i = 0; i < MaxPlayerCount; i++)
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
		Winners[i] = nullptr;
    }
}

Grid::~Grid()
{
    delete pIn;
    delete pOut;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        delete PlayerList[i];
    }
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
  
    CellPosition pos = pNewObject->GetPosition();
    CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
    pNewObject->SetCell(CellList[pos.VCell()][pos.HCell()]);
    return CellList[pos.VCell()][pos.HCell()];
}

void Grid::RemoveObjectFromCell(const CellPosition & pos)
{
    if (pos.IsValidCell())
    {
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
    }
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
    player->ClearDrawing(pOut);
    GameObject* pObjOld = player->GetCell()->GetGameObject();
    Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
    player->SetCell(newCell);
    player->Draw(pOut);
    GameObject* pObjNew = player->GetCell()->GetGameObject();
    if (pObjNew)
    {
        if (dynamic_cast<Elevator*>(pObjNew) && dynamic_cast<Elevator*>(pObjOld))
        {
            return;
        }
        pObjNew->Apply(this, player);
    }
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card) { Clipboard = card; }
Card* Grid::GetClipboard() const { return Clipboard; }

void Grid::SetEndGame(bool endGame) { this->endGame = endGame; }
bool Grid::GetEndGame() const { return endGame; }

void Grid::SetreachedGoal(bool reachedgoal)
{
	reachedGoal = reachedgoal;
}

bool Grid::GetreachedGoal()
{
    return reachedGoal;
}

void Grid::AdvanceCurrentPlayer()
{
    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}

int Grid::GetCurrentPlayernum() const {
    return currPlayerNumber;
}

void Grid::SetCurrentPlayernum(int p) {
    currPlayerNumber = p;
}

void Grid::AddWinner(Player* pPlayer)
{
	int Coins = pPlayer->GetCoins();
	int Steps = pPlayer->GetStepCount();
    if (pPlayer == nullptr) {
        return;
	}
    if (NumOfWinners < MaxPlayerCount)
    {
        if (NumOfWinners == 0 || Coins > winnerCoins || (Coins == winnerCoins && Steps < winnerSteps))
        {
            winnerCoins = Coins;
            winnerSteps = Steps;
            winnerPlayerNum = pPlayer->GetPlayerNum();
		}
        Winners[NumOfWinners] = pPlayer;
        NumOfWinners++;
	}
}

void Grid::displayWinner()
{
	Output* pOut = GetOutput();
    if (endGame) {
        if (NumOfWinners > 0)
        {
            pOut->printWinner(winnerPlayerNum);
        }
    }
}

Cell* Grid::GetCellFromPosition(CellPosition position) const
{
    if (position.IsValidCell())
    {
        return CellList[position.VCell()][position.HCell()];
    }
    return nullptr;
}

void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR: {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case CARD:
            {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }default:
                break;
            }
        }
    }
}

Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell();
    for (int i = position.VCell(); i >= 0; i--)
    {
        for (int j = startH; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj);
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        resetInterface();
    }
    else
    {
        /*string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += ", ";
        }
        playersInfo += " | Turn = P" + to_string(currPlayerNumber);
       pOut->PrintPlayersInfo(playersInfo);*/
        if (endGame) {
            pOut->printWinner(winnerPlayerNum);
        }
        else {
            for (int i = 0; i < MaxPlayerCount; i++) {
                pOut->PrintPlayersInfo(i, PlayerList[i]->GetWallet(), PlayerList[i]->GetStepCount(), GetCurrentPlayernum());
            }
		}
    }
}
void Grid::ClearGrid()
{
    for (int i = 0; i < NumVerticalCells; i++) {
        for (int j = 0; j < NumHorizontalCells; j++) {
            CellPosition pos(i, j);
            RemoveObjectFromCell(pos);
        }
    }
}
void Grid::resetInterface() const
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j]->DrawCellOrCard(pOut);
        }
    }

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j]->DrawElevator(pOut);
        }
    }
}
void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
Elevator* Grid::HasElevator(const CellPosition& pos) const { 
    return CellList[pos.VCell()][pos.HCell()]->HasElevator();
}	
Card* Grid::HasCard(const CellPosition& pos) const{
    return CellList[pos.VCell()][pos.HCell()]->HasCard();

}
