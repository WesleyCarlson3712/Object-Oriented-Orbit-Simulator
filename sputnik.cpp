/***********************************************************************
 * Source File:
 *    Sputnik : Represents the Sputnik satellite
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of the Sputnik satellite.
 ************************************************************************/

#include "sputnik.h"
#include "fragment.h"
#include "uiDraw.h"

 /*********************************************
  * Sputnik : DEFAULT CONSTRUCTOR
  *********************************************/
Sputnik::Sputnik() :
   Satellite()
{
   radius = 4.0;
}

/*********************************************
 * Sputnik : NON-DEFAULT CONSTRUCTOR
 *********************************************/
Sputnik::Sputnik(const Position& position,
   const Velocity& velocity,
   const Angle& orientation,
   double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
   radius = 4.0;
}

/*********************************************
 * Sputnik : DRAW
 * Draw Sputnik on the screen.
 *********************************************/
void Sputnik::draw(ogstream& out)
{
   out.drawSputnik(position, orientation.getRadians());
}

/*********************************************
 * Sputnik : BREAK APART
 * Break into 4 fragments evenly spaced around 360 degrees.
 *********************************************/
void Sputnik::breakApart(std::vector<SpaceObject*>& spawned)
{
   spawned.push_back(new Fragment(*this, Angle(0.0)));
   spawned.push_back(new Fragment(*this, Angle(Angle::PI / 2.0)));
   spawned.push_back(new Fragment(*this, Angle(Angle::PI)));
   spawned.push_back(new Fragment(*this, Angle(3.0 * Angle::PI / 2.0)));
}