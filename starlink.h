/***********************************************************************
 * Header File:
 *    Starlink : Represents a Starlink satellite
 * Author:
 *    Wesley Carlson
 * Summary:
 *    A physical Starlink satellite in orbit.
 ************************************************************************/

#pragma once

#include "satellite.h"
#include "satellitePart.h"

/*********************************************
 * StarlinkBody
 * Detached body of a broken Starlink satellite.
 *********************************************/
class StarlinkBody : public SatellitePart
{
public:
   StarlinkBody(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * StarlinkArray
 * Detached solar array of a broken Starlink satellite.
 *********************************************/
class StarlinkArray : public SatellitePart
{
public:
   StarlinkArray(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * Starlink
 * Child class of Satellite representing Starlink.
 *********************************************/
class Starlink : public Satellite
{
public:
   Starlink();
   Starlink(const Position& position,
      const Velocity& velocity,
      const Angle& orientation = Angle(),
      double rotationRate = 0.0);

   void draw(ogstream& out) override;
   void breakApart(std::vector<SpaceObject*>& spawned) override;
};