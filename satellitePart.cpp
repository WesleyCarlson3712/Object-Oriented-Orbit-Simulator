/***********************************************************************
 * Source File:
 *    SatellitePart : Abstract base class for broken satellite parts
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of shared satellite part spawn physics, orbital
 *    motion, and collision destruction.
 ************************************************************************/

#include "satellitePart.h"
#include "fragment.h"
#include "uiDraw.h"
#include <cmath>

 /*********************************************
  * SatellitePart : DEFAULT CONSTRUCTOR
  *********************************************/
SatellitePart::SatellitePart() :
   SpaceObject(),
   fragmentCount(0)
{
}

/*********************************************
 * SatellitePart : PARENT CONSTRUCTOR
 * Spawn a detached part from a parent satellite with a random
 * 5,000-9,000 m/s kick and 4-pixel separation offset.
 *********************************************/
SatellitePart::SatellitePart(const SpaceObject& parent,
   const Angle& kickDirection,
   double radius,
   int fragmentCount) :
   SpaceObject(),
   fragmentCount(fragmentCount)
{
   double radians = kickDirection.getRadians();
   double dirX = std::sin(radians);
   double dirY = std::cos(radians);
   double kickSpeed = random(MIN_KICK_SPEED, MAX_KICK_SPEED);
   double offsetPixels = radius + KICK_OFFSET_PIXELS;

   this->position = parent.getPosition();
   this->position.addPixelsX(offsetPixels * dirX);
   this->position.addPixelsY(offsetPixels * dirY);

   this->velocity = parent.getVelocity();
   this->velocity.addDX(kickSpeed * dirX);
   this->velocity.addDY(kickSpeed * dirY);

   this->orientation = parent.getOrientation();
   this->rotationRate = random(-MAX_SPIN_RATE, MAX_SPIN_RATE);
   this->radius = radius;
}

/*********************************************
 * SatellitePart : DETERMINISTIC CONSTRUCTOR
 * Spawn a part with explicit kick speed and spin rate (for testing).
 *********************************************/
SatellitePart::SatellitePart(const Position& parentPosition,
   const Velocity& parentVelocity,
   const Angle& kickDirection,
   double kickSpeed,
   double radius,
   int fragmentCount,
   double spinRate) :
   SpaceObject(),
   fragmentCount(fragmentCount)
{
   double radians = kickDirection.getRadians();
   double dirX = std::sin(radians);
   double dirY = std::cos(radians);
   double offsetPixels = radius + KICK_OFFSET_PIXELS;

   this->position = parentPosition;
   this->position.addPixelsX(offsetPixels * dirX);
   this->position.addPixelsY(offsetPixels * dirY);

   this->velocity = parentVelocity;
   this->velocity.addDX(kickSpeed * dirX);
   this->velocity.addDY(kickSpeed * dirY);

   this->rotationRate = spinRate;
   this->radius = radius;
}

/*********************************************
 * SatellitePart : UPDATE
 * Advance the part under Earth's gravity using Velocity Verlet
 * integration. Parts do not expire over time.
 *********************************************/
void SatellitePart::update(double time)
{
   if (!isAlive())
      return;

   Acceleration accelStart = computeGravity();
   updatePosition(accelStart, time);

   Acceleration accelEnd = computeGravity();
   Acceleration avgAccel(
      0.5 * (accelStart.getDDX() + accelEnd.getDDX()),
      0.5 * (accelStart.getDDY() + accelEnd.getDDY()));

   updateVelocity(avgAccel, time);
   updateRotation(time);
}

/*********************************************
 * SatellitePart : ON COLLISION
 * Mark the part inactive and spawn its fragments.
 *********************************************/
void SatellitePart::onCollision(std::vector<SpaceObject*>& spawned)
{
   destroy(spawned);
}

/*********************************************
 * SatellitePart : DESTROY
 * Mark the part dead and spawn its fragments around 360 degrees.
 *********************************************/
void SatellitePart::destroy(std::vector<SpaceObject*>& spawned)
{
   SpaceObject::destroy();

   if (fragmentCount <= 0)
      return;

   double step = (2.0 * Angle::PI) / static_cast<double>(fragmentCount);
   for (int i = 0; i < fragmentCount; ++i)
      spawned.push_back(new Fragment(*this, Angle(i * step)));
}