/***********************************************************************
 * Source File:
 *    GPS : Represents a GPS satellite
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of the GPS satellite.
 ************************************************************************/

#include "gps.h"
#include "uiDraw.h"

/*********************************************
 * GPSCenter : CONSTRUCTOR & DRAW
 * Radius: 7 px, breaks into 3 fragments.
 *********************************************/
GPSCenter::GPSCenter(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 7.0, 3)
{
}

void GPSCenter::draw(ogstream& out)
{
   out.drawGPSCenter(position, orientation.getRadians());
}

/*********************************************
 * GPSLeft : CONSTRUCTOR & DRAW
 * Radius: 8 px, breaks into 3 fragments.
 *********************************************/
GPSLeft::GPSLeft(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 8.0, 3)
{
}

void GPSLeft::draw(ogstream& out)
{
   out.drawGPSLeft(position, orientation.getRadians());
}

/*********************************************
 * GPSRight : CONSTRUCTOR & DRAW
 * Radius: 8 px, breaks into 3 fragments.
 *********************************************/
GPSRight::GPSRight(const SpaceObject& parent, const Angle& kickDirection) :
   SatellitePart(parent, kickDirection, 8.0, 3)
{
}

void GPSRight::draw(ogstream& out)
{
   out.drawGPSRight(position, orientation.getRadians());
}

/*********************************************
 * GPS : DEFAULT CONSTRUCTOR
 * Defaults to standard GPS orbit facing Earth.
 *********************************************/
GPS::GPS() :
   Satellite(Position(0.0, 26560000.0),
      Velocity(-3880.0, 0.0),
      Angle(Angle::PI / 2.0),
      GPS_ROTATION_RATE)
{
   radius = 12.0;
}

/*********************************************
 * GPS : NON-DEFAULT CONSTRUCTOR
 *********************************************/
GPS::GPS(const Position& position,
   const Velocity& velocity,
   const Angle& orientation,
   double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
   radius = 12.0;
}

/*********************************************
 * GPS : DRAW
 * Draw GPS satellite on the screen.
 *********************************************/
void GPS::draw(ogstream& out)
{
   out.drawGPS(position, orientation.getRadians());
}

/*********************************************
 * GPS : BREAK APART
 * Stub for future part and fragment generation.
 *********************************************/
void GPS::breakApart(std::vector<SpaceObject*>& spawned)
{
   (void)spawned;
}