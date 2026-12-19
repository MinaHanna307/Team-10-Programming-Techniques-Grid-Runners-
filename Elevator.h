#pragma once


#include "GameObject.h"

// Concrete GameObject representing dynamic multi-node Elevators
class Elevator : public GameObject
{
    Cell** targetElevatorsCells; // Connected target elevator cells (1 to 4)
    int actualNumofConnectedElevators;
    int groupNo;
	static int ElevatorCount; // Static counter for elevators
	static int GroupCount; // Static counter for elevator groups
public:
    Elevator(const CellPosition& elevatorPos);
    virtual ~Elevator();

    void AddTargetElevatorCell(Cell* c);

     Cell* * getTargetElevatorsCells() const;
    int getActualNumofConnectedElevators() const;
    void setActualNumofConnectedElevators(int) ;
    static int getElevatorCount();

    virtual void Draw(Output* pOut) const override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;

    void formElevatorsGroup();  //Update all other elevators in the targetElevatorsCells to have the other elevators cells 
};
