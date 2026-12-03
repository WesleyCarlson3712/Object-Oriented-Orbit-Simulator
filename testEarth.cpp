/***********************************************************************
 * Source File:
 *    Test Earth : Test the Earth class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Earth
 ************************************************************************/

#include "testEarth.h"

void TestEarth::run()
{
   construct_default();
   update();

   report("Earth");
}

void TestEarth::construct_default()
{
   // SETUP

   // TEST
   Earth earth;

   // VERIFY
   assertEquals(earth.getPosition().getMetersX(), 0.0);
   assertEquals(earth.getPosition().getMetersY(), 0.0);
   assertEquals(earth.getRadius(), Earth::EARTH_RADIUS);
   assertEquals(earth.orientation.getRadians(), 0.0);
   assertEquals(
      earth.rotationRate,
      -2.0 * Angle::PI / (24.0 * 60.0 * 60.0));
}

void TestEarth::update()
{
   // SETUP
   Earth earth;
   const double seconds = 48.0;
   const double expected =
      -2.0 * Angle::PI * seconds / (24.0 * 60.0 * 60.0);

   // TEST
   earth.update(seconds);

   // VERIFY
   assertEqualsTolerance(
      earth.orientation.getRadians(),
      expected,
      0.0000001);
}