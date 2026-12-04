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
 * Break into telescope, computer, left array, and right array.
 *********************************************/
void Hubble::breakApart(std::vector<SpaceObject*>& spawned)
{
   spawned.push_back(new HubbleTelescope(*this, Angle(Angle::PI / 2.0)));
   spawned.push_back(new HubbleComputer(*this, Angle(3.0 * Angle::PI / 2.0)));
   spawned.push_back(new HubbleLeft(*this, Angle(0.0)));
   spawned.push_back(new HubbleRight(*this, Angle(Angle::PI)));
}