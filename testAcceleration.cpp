/***********************************************************************
 * Source File:
 *    Test Acceleration : Test the Acceleration class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Acceleration
 ************************************************************************/

#include "testAcceleration.h"

void TestAcceleration::run()
{
   construct_default();
   construct_nonDefault();
   getDDX();
   getDDY();
   getMagnitude();
   getMagnitude_zero();
   getMagnitude_negative();
   setDDX();
   setDDY();
   add();
   add_cancelling();

   report("Acceleration");
}

void TestAcceleration::construct_default()
{
   // SETUP

   // TEST
   Acceleration acceleration;

   // VERIFY
   assertEquals(acceleration.ddx, 0.0);
   assertEquals(acceleration.ddy, 0.0);
}

void TestAcceleration::construct_nonDefault()
{
   // SETUP
   double ddx = 3.0;
   double ddy = 4.0;

   // TEST
   Acceleration acceleration(ddx, ddy);

   // VERIFY
   assertEquals(acceleration.ddx, 3.0);
   assertEquals(acceleration.ddy, 4.0);
}

void TestAcceleration::getDDX()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);

   // TEST
   double ddx = acceleration.getDDX();

   // VERIFY
   assertEquals(ddx, 3.0);
}

void TestAcceleration::getDDY()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);

   // TEST
   double ddy = acceleration.getDDY();

   // VERIFY
   assertEquals(ddy, 4.0);
}

void TestAcceleration::getMagnitude()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);

   // TEST
   double magnitude = acceleration.getMagnitude();

   // VERIFY
   assertEquals(magnitude, 5.0);
}

void TestAcceleration::getMagnitude_zero()
{
   // SETUP
   Acceleration acceleration(0.0, 0.0);

   // TEST
   double magnitude = acceleration.getMagnitude();

   // VERIFY
   assertEquals(magnitude, 0.0);
}

void TestAcceleration::getMagnitude_negative()
{
   // SETUP
   Acceleration acceleration(-6.0, -8.0);

   // TEST
   double magnitude = acceleration.getMagnitude();

   // VERIFY
   assertEquals(magnitude, 10.0);
}

void TestAcceleration::setDDX()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);

   // TEST
   acceleration.setDDX(-2.0);

   // VERIFY
   assertEquals(acceleration.ddx, -2.0);
   assertEquals(acceleration.ddy, 4.0);
}

void TestAcceleration::setDDY()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);

   // TEST
   acceleration.setDDY(-2.0);

   // VERIFY
   assertEquals(acceleration.ddx, 3.0);
   assertEquals(acceleration.ddy, -2.0);
}

void TestAcceleration::add()
{
   // SETUP
   Acceleration acceleration(3.0, 4.0);
   Acceleration rhs(2.0, -1.0);

   // TEST
   acceleration.add(rhs);

   // VERIFY
   assertEquals(acceleration.ddx, 5.0);
   assertEquals(acceleration.ddy, 3.0);
}

void TestAcceleration::add_cancelling()
{
   // SETUP
   Acceleration acceleration(7.5, -4.2);
   Acceleration opposite(-7.5, 4.2);

   // TEST
   acceleration.add(opposite);

   // VERIFY
   assertEqualsTolerance(acceleration.ddx, 0.0, 0.00001);
   assertEqualsTolerance(acceleration.ddy, 0.0, 0.00001);
}