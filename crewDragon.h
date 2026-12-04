/***********************************************************************
 * Header File:
 *    CrewDragon : Represents the Crew Dragon spacecraft
 * Author:
 *    Wesley Carlson
 * Summary:
 *    A physical Crew Dragon spacecraft in orbit.
 ************************************************************************/

#pragma once

#include "satellite.h"
#include "satellitePart.h"

/*********************************************
 * CrewDragonCenter
 * Detached center capsule of a broken Crew Dragon.
 *********************************************/
class CrewDragonCenter : public SatellitePart
{
public:
   CrewDragonCenter(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * CrewDragonLeft
 * Detached left solar array of a broken Crew Dragon.
 *********************************************/
class CrewDragonLeft : public SatellitePart
{
public:
   CrewDragonLeft(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * CrewDragonRight
 * Detached right solar array of a broken Crew Dragon.
 *********************************************/
class CrewDragonRight : public SatellitePart
{
public:
   CrewDragonRight(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * CrewDragon
 * Child class of Satellite representing Crew Dragon.
 *********************************************/
class CrewDragon : public Satellite
{
public:
   CrewDragon();
   CrewDragon(const Position& position,
      const Velocity& velocity,
      const Angle& orientation = Angle(),
      double rotationRate = 0.0);

   void draw(ogstream& out) override;
   void breakApart(std::vector<SpaceObject*>& spawned) override;
};