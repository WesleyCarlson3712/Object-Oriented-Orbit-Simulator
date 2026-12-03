/***********************************************************************
 * Source File:
 *    Test Angle : Test the Angle class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Angle
 ************************************************************************/

#include "testAngle.h"

void TestAngle::run()
{
   // Constructors
   construct_default();
   construct_nonDefault();

   // Getters
   getRadians();
   getDegrees();
   getDx();
   getDy();

   // Setters
   setRadians();
   setDegrees();
   setDxDy();
   add();

   report("Angle");
}

void TestAngle::construct_default()
{
   // SETUP

   // TEST
   Angle angle;

   // VERIFY
   assertEquals(angle.radians, 0.0);
}

void TestAngle::construct_nonDefault()
{
   // SETUP
   double radians = Angle::PI / 2.0;

   // TEST
   Angle angle(radians);

   // VERIFY
   assertEquals(angle.radians, Angle::PI / 2.0);
}

void TestAngle::getRadians()
{
   // SETUP
   Angle angle;
   angle.radians = Angle::PI / 4.0;

   // TEST
   double radians = angle.getRadians();

   // VERIFY
   assertEquals(radians, Angle::PI / 4.0);
}

void TestAngle::getDegrees()
{
   // SETUP
   Angle angle(Angle::PI / 2.0);

   // TEST
   double degrees = angle.getDegrees();

   // VERIFY
   assertEquals(degrees, 90.0);
}

void TestAngle::getDx()
{
   // SETUP
   Angle angle(Angle::PI / 3.0);

   // TEST
   double dx = angle.getDx();

   // VERIFY
   assertEquals(dx, 0.5);
}

void TestAngle::getDy()
{
   // SETUP
   Angle angle(Angle::PI / 6.0);

   // TEST
   double dy = angle.getDy();

   // VERIFY
   assertEquals(dy, 0.5);
}

void TestAngle::setRadians()
{
   // SETUP
   Angle angle;

   // TEST
   angle.setRadians(Angle::PI);

   // VERIFY
   assertEquals(angle.radians, Angle::PI);
   assertEquals(angle.getDegrees(), 180.0);
}

void TestAngle::setDegrees()
{
   // SETUP
   Angle angle;

   // TEST
   angle.setDegrees(270.0);

   // VERIFY
   assertEquals(angle.radians, Angle::PI * 1.5);
   assertEquals(angle.getDegrees(), 270.0);
}

void TestAngle::setDxDy()
{
   // SETUP
   Angle angle;

   // TEST
   angle.setDxDy(0.0, -1.0);

   // VERIFY
   assertEquals(angle.getRadians(), -Angle::PI / 2.0);
}

void TestAngle::add()
{
   // SETUP
   Angle angle(Angle::PI / 4.0);

   // TEST
   Angle& result = angle.add(Angle::PI / 4.0);

   // VERIFY
   assertUnit(&result == &angle);
   assertEquals(angle.getRadians(), Angle::PI / 2.0);
}