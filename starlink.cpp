/***********************************************************************
 * Source File:
 *    Starlink : Represents a Starlink satellite
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of a Starlink satellite.
 ************************************************************************/

#include "starlink.h"
#include "uiDraw.h"

/*********************************************
 * StarlinkBody : CONSTRUCTOR & DRAW
 * Radius: 2 px, breaks into 3 fragments.
 *********************************************/
StarlinkBody::StarlinkBody(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 2.0, 3)
{
}

void StarlinkBody::draw(ogstream& out)
{
   out.drawStarlinkBody(position, orientation.getRadians());
}

/*********************************************
 * StarlinkArray : CONSTRUCTOR & DRAW
 * Radius: 4 px, breaks into 3 fragments.
 *********************************************/
StarlinkArray::StarlinkArray(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 4.0, 3)
{
}

void StarlinkArray::draw(ogstream& out)
{
   out.drawStarlinkArray(position, orientation.getRadians());
}

/*********************************************
 * Starlink : DEFAULT CONSTRUCTOR
  *********************************************/
Starlink::Starlink() :
   Satellite()
{
   radius = 6.0;
}

/*********************************************
 * Starlink : NON-DEFAULT CONSTRUCTOR
 *********************************************/
Starlink::Starlink(const Position& position,
   const Velocity& velocity,
   const Angle& orientation,
   double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
   radius = 6.0;
}

/*********************************************
 * Starlink : DRAW
 * Draw Starlink on the screen.
 *********************************************/
void Starlink::draw(ogstream& out)
{
   out.drawStarlink(position, orientation.getRadians());
}

/*********************************************
 * Starlink : BREAK APART
 * Stub for future collision handling.
 *********************************************/
void Starlink::breakApart(std::vector<SpaceObject*>& spawned)
{
   (void)spawned;
}