#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	vCell = -1; 
	hCell = -1; 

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
	return true;
	
}

//TODO
bool CellPosition::SetHCell(int h) 
{
	return true;
	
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
bool CellPosition::IsValidCell() const 
{
	return true;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO
int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	int x=0;
	return x;
}

//TODO
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	CellPosition cellPos(0, 0);
	return cellPos;
}

//TODO
void CellPosition::AddCellNum (int addedNum)
{
	
}
