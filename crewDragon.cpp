/***********************************************************************
 * Source File:
 *    CrewDragon : Represents the Crew Dragon spacecraft
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of the Crew Dragon spacecraft.
 ************************************************************************/

#include "crewDragon.h"
#include "fragment.h"
#include "uiDraw.h"

/*********************************************
 * CrewDragonCenter : CONSTRUCTOR & DRAW
 * Radius: 6 px, breaks into 4 fragments.
 *********************************************/
CrewDragonCenter::CrewDragonCenter(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 6.0, 4)
{
}

void CrewDragonCenter::draw(ogstream& out)
{
   out.drawCrewDragonCenter(position, orientation.getRadians());
}

/*********************************************
 * CrewDragonLeft : CONSTRUCTOR & DRAW
 * Radius: 6 px, breaks into 2 fragments.
 *********************************************/
CrewDragonLeft::CrewDragonLeft(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 6.0, 2)
{
}

void CrewDragonLeft::draw(ogstream& out)
{
   out.drawCrewDragonLeft(position, orientation.getRadians());
}

/*********************************************
 * CrewDragonRight : CONSTRUCTOR & DRAW
 * Radius: 6 px, breaks into 2 fragments.
 *********************************************/
CrewDragonRight::CrewDragonRight(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 6.0, 2)
{
}

void CrewDragonRight::draw(ogstream& out)
{
   out.drawCrewDragonRight(position, orientation.getRadians());
}

/*********************************************
 * CrewDragon : DEFAULT CONSTRUCTOR
  *********************************************/
CrewDragon::CrewDragon() :
   Satellite()
{
   radius = 7.0;
}

/*********************************************
 * CrewDragon : NON-DEFAULT CONSTRUCTOR
 *********************************************/
CrewDragon::CrewDragon(const Position& position,
   const Velocity& velocity,
   const Angle& orientation,
   double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
   radius = 7.0;
}

/*********************************************
 * CrewDragon : DRAW
 * Draw Crew Dragon on the screen.
 *********************************************/
void CrewDragon::draw(ogstream& out)
{
   out.drawCrewDragon(position, orientation.getRadians());
}

/*********************************************
 * CrewDragon : BREAK APART
 * Break into center, left array, right array, and 2 fragments.
 *********************************************/
void CrewDragon::breakApart(std::vector<SpaceObject*>& spawned)
{
   spawned.push_back(new CrewDragonCenter(*this, Angle(0.0)));
   spawned.push_back(new CrewDragonLeft(*this, Angle(2.0 * Angle::PI / 3.0)));
   spawned.push_back(new CrewDragonRight(*this, Angle(4.0 * Angle::PI / 3.0)));
   spawned.push_back(new Fragment(*this, Angle(Angle::PI / 3.0)));
   spawned.push_back(new Fragment(*this, Angle(5.0 * Angle::PI / 3.0)));
}