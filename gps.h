/***********************************************************************
 * Header File:
 *    GPS : Represents a GPS satellite
 * Author:
 *    Wesley Carlson
 * Summary:
 *    A physical GPS satellite in orbit.
 ************************************************************************/

#pragma once

#include "satellite.h"
#include "satellitePart.h"

/*********************************************
 * GPSCenter
 * Detached center body of a broken GPS satellite.
 *********************************************/
class GPSCenter : public SatellitePart
{
public:
   GPSCenter(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * GPSLeft
 * Detached left solar array of a broken GPS satellite.
 *********************************************/
class GPSLeft : public SatellitePart
{
public:
   GPSLeft(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * GPSRight
 * Detached right solar array of a broken GPS satellite.
 *********************************************/
class GPSRight : public SatellitePart
{
public:
   GPSRight(const SpaceObject& parent, const Angle& kickDirection);
   void draw(ogstream& out) override;
};

/*********************************************
 * GPS
 * Child class of Satellite representing a GPS satellite.
 *********************************************/
class GPS : public Satellite
{
public:
   // Exact angular velocity for GPS orbit to continuously face Earth (rad/sec)
   // Orbital period at r = 26,560 km, v = 3,880 m/s is 30.057 player seconds at 30 fps
   static constexpr double GPS_ROTATION_RATE =
      -(2.0 * Angle::PI / 30.057) * ((48.0 * 60.0) / (24.0 * 60.0 * 60.0)) / 48.0;

   GPS();
   GPS(const Position& position,
      const Velocity& velocity,
      const Angle& orientation = Angle(),
      double rotationRate = GPS_ROTATION_RATE);

   void draw(ogstream& out) override;
   void breakApart(std::vector<SpaceObject*>& spawned) override;
};