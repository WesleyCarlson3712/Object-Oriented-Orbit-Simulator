/***********************************************************************
 * Header File:
 *    SpaceObject : Base class for physical objects in orbit
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Base class for all physical entities orbiting Earth.
 ************************************************************************/

#pragma once

#include <vector>

#include "acceleration.h"
#include "angle.h"
#include "position.h"
#include "velocity.h"

class ogstream;
class TestSpaceObject;
class TestSatellite;
class TestShip;

/*********************************************
 * SpaceObject
 * The common base class for physical objects in the simulation.
 *********************************************/
class SpaceObject
{
   friend TestSpaceObject;
   friend TestSatellite;
   friend TestShip;

public:
   /*********************************************
    * DESTRUCTOR
    * Destroy a space object through a base pointer.
    *********************************************/
   virtual ~SpaceObject() = default;

   /*********************************************
    * UPDATE
    * Advance the object through one time step.
    *********************************************/
   virtual void update(double time) = 0;

   /*********************************************
    * DRAW
    * Draw the object.
    *********************************************/
   virtual void draw(ogstream& out) = 0;

   /*********************************************
    * ON COLLISION
    * Handle a collision by marking this object inactive.
    * Subclasses may override to spawn parts or fragments.
    *********************************************/
   virtual void onCollision(std::vector<SpaceObject*>& spawned)
   {
      (void)spawned;
      destroy();
   }

   /*********************************************
    * COLLIDES WITH
    * Determine whether this object overlaps another object.
    *********************************************/
   bool collidesWith(const SpaceObject& other) const;

   /*********************************************
    * IS ALIVE
    * Determine whether this object is active.
    *********************************************/
   bool isAlive() const { return alive; }

   /*********************************************
    * DESTROY
    * Mark this object as inactive.
    *********************************************/
   void destroy() { alive = false; }

   /*********************************************
    * ROTATE
    * Change the object's orientation by an angle in radians.
    *********************************************/
   void rotate(double delta);

   /*********************************************
    * GET ORIENTATION
    * Return the object's current orientation.
    *********************************************/
   Angle getOrientation() const { return orientation; }

   /*********************************************
    * GETTERS
    *********************************************/
   double getRadius() const { return radius; }
   const Position& getPosition() const { return position; }
   const Velocity& getVelocity() const { return velocity; }

protected:
   SpaceObject();

   void updatePosition(const Acceleration& acceleration, double time);
   void updateVelocity(const Acceleration& acceleration, double time);
   void updateRotation(double time);
   Acceleration computeGravity() const;

   Position position;
   Velocity velocity;
   double radius;
   bool alive;

   Angle orientation;
   double rotationRate;
};
