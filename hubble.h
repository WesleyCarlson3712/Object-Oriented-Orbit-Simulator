/***********************************************************************
 * Header File:
 *    Hubble : Represents the Hubble Space Telescope
 * Author:
 *    Wesley Carlson
 * Summary:
 *    A physical Hubble telescope in orbit.
 ************************************************************************/

#pragma once

#include "satellite.h"
#include "satellitePart.h"

/*********************************************
 * HubbleTelescope
 * Detached main telescope tube of a broken Hubble.
 *********************************************/
class HubbleTelescope : public SatellitePart
{
public:
   HubbleTelescope(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * HubbleComputer
 * Detached computer module of a broken Hubble.
 *********************************************/
class HubbleComputer : public SatellitePart
{
public:
   HubbleComputer(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * HubbleLeft
 * Detached left solar array of a broken Hubble.
 *********************************************/
class HubbleLeft : public SatellitePart
{
public:
   HubbleLeft(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * HubbleRight
 * Detached right solar array of a broken Hubble.
 *********************************************/
class HubbleRight : public SatellitePart
{
public:
   HubbleRight(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * Hubble
 * Child class of Satellite representing Hubble.
 *********************************************/
class Hubble : public Satellite
{
public:
   Hubble();
   Hubble(const Position& position,
      const Velocity& velocity,
      const Angle& orientation = Angle(),
      double rotationRate = 0.0);

   void draw(ogstream& out) override;
   void breakApart(std::vector<SpaceObject*>& spawned) override;
};