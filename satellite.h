/***********************************************************************
 * Header File:
 *    Satellite : Abstract base class for satellites orbiting the Earth
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Defines the Satellite abstract base class.
 ************************************************************************/

#pragma once

#include <vector>
#include "spaceObject.h"

class TestSatellite;

/*********************************************
 * Satellite
 * An abstract physical satellite that orbits the Earth.
 * Subtypes specialize draw() and breakApart().
 *********************************************/
class Satellite : public SpaceObject
{
   friend TestSatellite;

public:
   // Average ~2 real-life minutes at 30 fps (3600 frames) before going defunct
   static constexpr int DEFUNCT_CHANCE_FRAMES = 3600;
   // Full rotation in ~3 real-life seconds (90 frames * 48 sim sec/frame = 4320 sim sec)
   static constexpr double UNCONTROLLED_SPIN_SPEED =
      (2.0 * Angle::PI) / (3.0 * 30.0 * 48.0);

   Satellite();
   Satellite(const Position& position,
             const Velocity& velocity,
             const Angle& orientation,
             double rotationRate);

   virtual ~Satellite() = default;

   void update(double time) override;
   void draw(ogstream& out) override = 0;
   void onCollision(std::vector<SpaceObject*>& spawned) override;

   virtual void breakApart(std::vector<SpaceObject*>& spawned) = 0;

   void makeDefunct();
   bool isDefunct() const;

protected:
   void beginUncontrolledSpin();

   bool defunct;
   double uncontrolledRotationRate;
};