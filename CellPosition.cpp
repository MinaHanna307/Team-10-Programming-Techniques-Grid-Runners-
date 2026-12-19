#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	CellPosition();

	SetVCell(v);
	SetHCell(h);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO  
bool CellPosition::SetVCell(int v) 
{
	if (v <= 8 && v >= 0) {
		vCell = v;
		return true;
	}
	return false;
	
}

//TODO 
bool CellPosition::SetHCell(int h) 
{
	if (h <= 10 && h >= 0) {
		hCell = h;
		return true;
	}
	return false;
}

int CellPosition::VCell() const 
{
	return vCell;
}

int CellPosition::HCell() const 
{
	return hCell;
}

//TODO 
bool CellPosition::IsValidCell() const // Validates if the cell is within the grid
{
	int hcell = this->HCell(); // gets the column
	int vcell = this->VCell(); // gets the row
	if (hcell >= 0 && hcell < NumHorizontalCells && vcell >= 0 && vcell < NumVerticalCells)
		return true;
	return false;
}

bool CellPosition::IsValidCellNum(int cellNum) // Validates if the cell number is valid
{
	if (cellNum >= 1 && cellNum <= 99)
		return true;
	return false;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO 
int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	int vc = cellPosition.VCell(); //Get the row
	int hc = cellPosition.HCell(); //Get the column

	int x = 11 * (8 - vc) + hc + 1; //Calculate cell number

	return x;
}

//TODO 
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	if (IsValidCellNum(cellNum)) {
	CellPosition cellPos(0, 0);
	int h = (cellNum-1) % 11 ; //Calculate the column 
	int v = 8 - ((cellNum - 1) / 11); //Calculate the row
	cellPos.SetHCell(h);
	cellPos.SetVCell(v);
	return cellPos;
	}
	else {
		return CellPosition(-1, -1); // Return an invalid position if the cell number is not valid
	}
}

//TODO 
void CellPosition::AddCellNum (int addedNum)
{
	if (addedNum <= 6 && addedNum >= 1) {
		int np = GetCellNum() + addedNum;
		if (IsValidCellNum(np)) {
			CellPosition cpnew = GetCellPositionFromNum(np);
			hCell = cpnew.HCell();
			vCell = cpnew.VCell();
		}
	}

}
