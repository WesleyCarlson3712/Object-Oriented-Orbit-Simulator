/***********************************************************************
 * Header File:
 *    Earth : Represents the Earth
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Represents the Earth at the center of the orbit simulation.
 ************************************************************************/

#pragma once

#include "angle.h"
#include "position.h"

class ogstream;
class TestEarth;

/*********************************************
 * Earth
 * Represents the Earth in the orbit simulation.
 *********************************************/
class Earth
{
   friend TestEarth;

public:
   static constexpr double EARTH_RADIUS = 6378000.0;

   /*********************************************
    * CONSTRUCTOR
    * Initialize Earth at the origin with its normal rotation rate.
    *********************************************/
   Earth();

   /*********************************************
    * GETTERS
    *********************************************/
   const Position& getPosition() const { return position; }
   double getRadius() const            { return EARTH_RADIUS; }

   /*********************************************
    * UPDATE
    * Rotate Earth through one time step.
    *********************************************/
   void update(double time);

   /*********************************************
    * DRAW
    * Draw Earth at its current orientation.
    *********************************************/
   void draw(ogstream& out);

private:
   Position position;
   Angle orientation;
   double rotationRate;
};