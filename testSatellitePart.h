#pragma once
/***********************************************************************
 * Header File:
 *    Test SatellitePart : Test the SatellitePart base class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All unit tests for SatellitePart, acting as a test double.
 ************************************************************************/

#pragma once

#include "satellitePart.h"
#include "unitTest.h"

 /*********************************************
  * TestSatellitePart
  * Test double inheriting from abstract SatellitePart.
  *********************************************/
class TestSatellitePart : public SatellitePart, public UnitTest
{
public:
   TestSatellitePart();
   TestSatellitePart(const SpaceObject& parent,
      const Angle& kickDirection,
      double radius,
      int fragmentCount);
   TestSatellitePart(const Position& parentPosition,
      const Velocity& parentVelocity,
      const Angle& kickDirection,
      double kickSpeed,
      double radius,
      int fragmentCount,
      double spinRate = 0.0);

   void draw(ogstream& out) override;

   void run();

private:
   void testConstruct_default();
   void testConstruct_fromParent();
   void testConstruct_deterministic();
   void testUpdate_gravityAndNonExpiring();
   void testDestroy();
   void testOnCollision();
   void testDraw();

   // Concrete part subclass tests
   void testGPSParts();
   void testHubbleParts();
   void testCrewDragonParts();
   void testStarlinkParts();
};