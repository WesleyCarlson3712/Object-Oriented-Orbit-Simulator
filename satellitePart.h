#pragma once
/***********************************************************************
 * Header File:
 *    SatellitePart : Abstract base class for broken satellite parts
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Represents a detached piece of a broken satellite that orbits Earth
 *    permanently until destroyed by a collision.
 ************************************************************************/

#pragma once

#include <vector>
#include "spaceObject.h"

class TestSatellitePart;

/*********************************************
 * SatellitePart
 * Abstract base class for detached satellite parts.
 *********************************************/
class SatellitePart : public SpaceObject
{
   friend TestSatellitePart;

public:
   static constexpr double KICK_OFFSET_PIXELS = 4.0;
   static constexpr double MIN_KICK_SPEED = 5000.0;
   static constexpr double MAX_KICK_SPEED = 9000.0;
   static constexpr double MAX_SPIN_RATE = 0.002;

   SatellitePart();
   SatellitePart(const SpaceObject& parent,
      const Angle& kickDirection,
      double radius,
      int fragmentCount);
   SatellitePart(const Position& parentPosition,
      const Velocity& parentVelocity,
      const Angle& kickDirection,
      double kickSpeed,
      double radius,
      int fragmentCount,
      double spinRate = 0.0);

   virtual ~SatellitePart() = default;

   void update(double time) override;
   void draw(ogstream& out) override = 0;
   void onCollision(std::vector<SpaceObject*>& spawned) override;

   virtual void destroy(std::vector<SpaceObject*>& spawned);

   int getFragmentCount() const { return fragmentCount; }

protected:
   int fragmentCount;
};