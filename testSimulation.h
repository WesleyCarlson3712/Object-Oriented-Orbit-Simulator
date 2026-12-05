/***********************************************************************
 * Header File:
 *    Test Simulation : Test the Simulation class and collision detection
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Isolated unit tests for Simulation collision detection,
 *    debris spawning, and inactive object cleanup.
 ************************************************************************/

#pragma once

#include "simulation.h"
#include "unitTest.h"

 /*********************************************
  * TestSimulation
  * Unit tests for Simulation collision handling and cleanup.
  *********************************************/
class TestSimulation : public UnitTest
{
public:
   void run();

private:
   void construct_empty();
   void construct_default();
   void addObject();
   void collidesWithEarth_outside();
   void collidesWithEarth_inside();
   void handleCollisions_noOverlap();
   void handleCollisions_twoObjects();
   void handleCollisions_objectHitsEarth();
   void handleCollisions_shipHitsObject();
   void handleCollisions_shipHitsEarth();
   void handleCollisions_projectileHitsSatellite();
   void handleCollisions_projectileHitsPart();
   void removeInactive();
};