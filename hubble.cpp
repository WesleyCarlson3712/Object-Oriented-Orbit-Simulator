/***********************************************************************
 * Source File:
 *    Hubble : Represents the Hubble Space Telescope
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of the Hubble Space Telescope.
 ************************************************************************/

#include "hubble.h"
#include "uiDraw.h"

/*********************************************
 * HubbleTelescope : CONSTRUCTOR & DRAW
 * Radius: 10 px, breaks into 3 fragments.
 *********************************************/
HubbleTelescope::HubbleTelescope(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 10.0, 3)
{
}

void HubbleTelescope::draw(ogstream& out)
{
   out.drawHubbleTelescope(position, orientation.getRadians());
}

/*********************************************
 * HubbleComputer : CONSTRUCTOR & DRAW
 * Radius: 7 px, breaks into 2 fragments.
 *********************************************/
HubbleComputer::HubbleComputer(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 7.0, 2)
{
}

void HubbleComputer::draw(ogstream& out)
{
   out.drawHubbleComputer(position, orientation.getRadians());
}

/*********************************************
 * HubbleLeft : CONSTRUCTOR & DRAW
 * Radius: 8 px, breaks into 2 fragments.
 *********************************************/
HubbleLeft::HubbleLeft(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 8.0, 2)
{
}

void HubbleLeft::draw(ogstream& out)
{
   out.drawHubbleLeft(position, orientation.getRadians());
}

/*********************************************
 * HubbleRight : CONSTRUCTOR & DRAW
 * Radius: 8 px, breaks into 2 fragments.
 *********************************************/
HubbleRight::HubbleRight(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 8.0, 2)
{
}

void HubbleRight::draw(ogstream& out)
{
   out.drawHubbleRight(position, orientation.getRadians());
}

/*********************************************
 * Hubble : DEFAULT CONSTRUCTOR
  *********************************************/
Hubble::Hubble() :
   Satellite()
{
   radius = 10.0;
}

/*********************************************
 * Hubble : NON-DEFAULT CONSTRUCTOR
 *********************************************/
Hubble::Hubble(const Position& position,
   const Velocity& velocity,
   const Angle& orientation,
   double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
   radius = 10.0;
}

/*********************************************
 * Hubble : DRAW
 * Draw Hubble on the screen.
 *********************************************/
void Hubble::draw(ogstream& out)
{
   out.drawHubble(position, orientation.getRadians());
}

/*********************************************
 * Hubble : BREAK APART
 * Stub for future collision handling.
 *********************************************/
void Hubble::breakApart(std::vector<SpaceObject*>& spawned)
{
   (void)spawned;
}