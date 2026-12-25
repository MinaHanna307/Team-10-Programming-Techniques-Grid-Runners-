#include "Player.h"

#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum)
{
	this->pCell = pCell;
	this->turnCount = 0;
	this->justRolledDiceNum = 0;
	previousskipturn = 0;  
	skipturn = 0;
	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet<1000 && wallet > -100) {
		this->wallet = wallet;
	}
	// Make any needed validations
}

int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetStepCount() const
{
	return stepCount;
}
void Player::SetStepCount(int StepCount)
{
	stepCount = StepCount;
}

void Player::SetTurnCount(int TurnCount) {
	turnCount = TurnCount;
}

int Player::GetCoins() const
{
	return wallet;
}

void Player::SetCoins(int coins) 
{
	wallet = coins;
}

void Player::IncTurnCount()
{
	Player::turnCount += 1;
}

void Player::IncStepCount(int stepCount)
{
	Player::stepCount += stepCount;
}
int Player::Getpreiousskipturn() const { return previousskipturn; }
int Player::GetPlayerNum()
{
	return playerNum;
}
int Player::Getskipturn() const { return skipturn; }
void Player::Setskipturn(int skip) { skipturn = skip; }

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];

	
	///TODO: use the appropriate output function to draw the player with "playerColor"
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor;
	if(pCell->GetCellPosition().GetCellNum() % 2)
	cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard1;
	else  
	cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard2;

	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
		pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==


	// 1- Increment the turnCount because calling Move() means that the player has rolled the dice once
	IncTurnCount();

	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	//    If yes, recharge wallet and reset the turnCount and return from the function (do NOT move)
	if (GetTurnCount() == 4)
	{
		SetWallet(GetWallet() + 10*diceNumber); // Recharge wallet
		SetTurnCount(0); // Reset turn count
		return;
	}

	if (GetWallet() < 1)
	{
		return;
	}

	// 3- Set the justRolledDiceNum with the passed diceNumber
		justRolledDiceNum = diceNumber;
		
	// 4- Get the player current cell position, say "pos", and add to it the diceNumber (update the position)
	//    Using the appropriate function of CellPosition class to update "pos"
	//	  Checking if the turn shoyld be skipped
		
		if (skipturn > 0) {
			previousskipturn = skipturn;
			skipturn -= 1;
		}
		else {
			previousskipturn = 0; 
			CellPosition pos = GetCell()->GetCellPosition();
			CellPosition previouspos=pos;
			pos.AddCellNum(diceNumber);
			if (pos.GetCellNum() != GetCell()->GetCellPosition().GetCellNum())
			{
				this->SetStepCount(this->GetStepCount() + diceNumber);
			}
			// 5- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos" (the updated one)
			//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
			pGrid->UpdatePlayerCell(this, pos);
			if (pGrid->HasElevator(previouspos)) {
				Output* pOut = pGrid->GetOutput();
				pOut->DrawElevator(previouspos);

			}
		}
	// 6- Apply() the game object of the reached cell (if any)
		//is done inside the UpdatePlayerCell function after updating the player cell

	// 7- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)
		if (GetCell()->GetCellPosition().GetCellNum() == NumVerticalCells * NumHorizontalCells )
		{
			pGrid->SetreachedGoal(true);
			pGrid->AddWinner(this);
		}
		if (playerNum == 3 && pGrid->GetreachedGoal())
			pGrid->SetEndGame(true);
}

//void Player::AppendPlayerInfo(string & playersInfo) const
//{
//	playersInfo += "P" + to_string(playerNum) + "(" ;
//	playersInfo += to_string(wallet) + ", ";
//	playersInfo += to_string(turnCount) + ")";
//}

void Player::ResetPlayer(Grid* pGrid)
{
	stepCount = 0;
	wallet = 100;
	turnCount = 0;
	previousskipturn = 0;  	
	skipturn = 0;
	CellPosition pos(8, 0);
	pGrid->UpdatePlayerCell(this, pos);
	SetCell(pGrid->GetCellFromPosition(pos));
}