/***********************************************************************
 * Source File:
 *    Satellite : Abstract base class for satellites orbiting the Earth
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Implementation of common satellite physics and behaviors.
 ************************************************************************/

#include "satellite.h"
#include "uiDraw.h"

/*********************************************
 * Satellite : DEFAULT CONSTRUCTOR
 *********************************************/
Satellite::Satellite() :
   SpaceObject(),
   defunct(false),
   uncontrolledRotationRate(0.0)
{
}

/*********************************************
 * Satellite : NON-DEFAULT CONSTRUCTOR
 * Initialize a satellite with its physical state.
 *********************************************/
Satellite::Satellite(const Position& position,
                     const Velocity& velocity,
                     const Angle& orientation,
                     double rotationRate) :
   SpaceObject(),
   defunct(false),
   uncontrolledRotationRate(0.0)
{
   this->position = position;
   this->velocity = velocity;
   this->orientation = orientation;
   this->rotationRate = rotationRate;
}

/*********************************************
 * Satellite : UPDATE
 * Advance the satellite through one time step using
 * Velocity Verlet integration to conserve orbital energy.
 *********************************************/
void Satellite::update(double time)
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

   if (!defunct && random(0, DEFUNCT_CHANCE_FRAMES) == 0)
      makeDefunct();
}

/*********************************************
 * Satellite : ON COLLISION
 * Mark the satellite dead and break it apart into
 * its constituent parts and/or fragments.
 *********************************************/
void Satellite::onCollision(std::vector<SpaceObject*>& spawned)
{
   destroy();
   breakApart(spawned);
}

/*********************************************
 * Satellite : MAKE DEFUNCT
 * Mark the satellite as no longer operational.
 *********************************************/
void Satellite::makeDefunct()
{
   defunct = true;
   beginUncontrolledSpin();
}

/*********************************************
 * Satellite : IS DEFUNCT
 * Determine whether the satellite is defunct.
 *********************************************/
bool Satellite::isDefunct() const
{
   return defunct;
}

/*********************************************
 * Satellite : BEGIN UNCONTROLLED SPIN
 * Begin uncontrolled rotation after the satellite becomes defunct.
 *********************************************/
void Satellite::beginUncontrolledSpin()
{
   double direction = (random(0, 2) == 0) ? 1.0 : -1.0;
   uncontrolledRotationRate = direction * UNCONTROLLED_SPIN_SPEED;
   rotationRate = uncontrolledRotationRate;
}
