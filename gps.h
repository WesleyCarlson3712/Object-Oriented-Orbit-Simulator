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

 /*********************************************
  * GPS
  * Child class of Satellite representing a GPS satellite.
  *********************************************/
class GPS : public Satellite
{
public:
   // Exact angular velocity for GPS orbit to continuously face Earth (rad/sec)
   static constexpr double GPS_ROTATION_RATE =
      -(3.14159 * 2.0 / 30.3) * ((48.0 * 60.0) / (24.0 * 60.0 * 60.0)) / 48.0;

   GPS();
   GPS(const Position& position,
      const Velocity& velocity,
      const Angle& orientation = Angle(),
      double rotationRate = GPS_ROTATION_RATE);

   void draw(ogstream& out) override;
   void breakApart(std::vector<SpaceObject*>& spawned) override;
};