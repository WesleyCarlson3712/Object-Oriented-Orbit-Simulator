/***********************************************************************
 * Source File:
 *    Test Velocity : Test the Velocity class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Velocity
 ************************************************************************/

#include "testVelocity.h"
#include <cmath>

void TestVelocity::run()
{
   construct_default();
   construct_nonDefault();
   getDX();
   getDY();
   getSpeed();
   getSpeed_zero();
   getSpeed_negative();
   getAngle();
   setDX();
   setDY();
   addDX();
   addDY();
   add();
   add_zeroAcceleration();
   add_negative();
   addAcceleration();

   report("Velocity");
}

void TestVelocity::construct_default()
{
   // SETUP

   // TEST
   Velocity velocity;

   // VERIFY
   assertEquals(velocity.dx, 0.0);
   assertEquals(velocity.dy, 0.0);
}

void TestVelocity::construct_nonDefault()
{
   // SETUP
   double dx = -3100.0;
   double dy = 0.0;

   // TEST
   Velocity velocity(dx, dy);

   // VERIFY
   assertEquals(velocity.dx, -3100.0);
   assertEquals(velocity.dy, 0.0);
}

void TestVelocity::getDX()
{
   // SETUP
   Velocity velocity;
   velocity.dx = 12.5;
   velocity.dy = -8.0;

   // TEST
   double dx = velocity.getDX();

   // VERIFY
   assertEquals(dx, 12.5);
   assertEquals(velocity.dy, -8.0);
}

void TestVelocity::getDY()
{
   // SETUP
   Velocity velocity;
   velocity.dx = 12.5;
   velocity.dy = -8.0;

   // TEST
   double dy = velocity.getDY();

   // VERIFY
   assertEquals(velocity.dx, 12.5);
   assertEquals(dy, -8.0);
}

void TestVelocity::getSpeed()
{
   // SETUP
   Velocity velocity(3.0, 4.0);

   // TEST
   double speed = velocity.getSpeed();

   // VERIFY
   assertEquals(speed, 5.0);
}

void TestVelocity::getSpeed_zero()
{
   // SETUP
   Velocity velocity(0.0, 0.0);

   // TEST
   double speed = velocity.getSpeed();

   // VERIFY
   assertEquals(speed, 0.0);
}

void TestVelocity::getSpeed_negative()
{
   // SETUP
   Velocity velocity(-3.0, -4.0);

   // TEST
   double speed = velocity.getSpeed();

   // VERIFY
   assertEquals(speed, 5.0);
}

void TestVelocity::getAngle()
{
   // SETUP
   Velocity velocity(3.0, 4.0);

   // TEST
   Angle angle = velocity.getAngle();

   // VERIFY
   assertEquals(angle.getRadians(), std::atan2(4.0, 3.0));
}

void TestVelocity::setDX()
{
   // SETUP
   Velocity velocity(10.0, 20.0);

   // TEST
   velocity.setDX(-3.5);

   // VERIFY
   assertEquals(velocity.dx, -3.5);
   assertEquals(velocity.dy, 20.0);
}

void TestVelocity::setDY()
{
   // SETUP
   Velocity velocity(10.0, 20.0);

   // TEST
   velocity.setDY(-3.5);

   // VERIFY
   assertEquals(velocity.dx, 10.0);
   assertEquals(velocity.dy, -3.5);
}

void TestVelocity::addDX()
{
   // SETUP
   Velocity velocity(10.0, 20.0);

   // TEST
   velocity.addDX(-3.5);

   // VERIFY
   assertEquals(velocity.dx, 6.5);
   assertEquals(velocity.dy, 20.0);
}

void TestVelocity::addDY()
{
   // SETUP
   Velocity velocity(10.0, 20.0);

   // TEST
   velocity.addDY(-3.5);

   // VERIFY
   assertEquals(velocity.dx, 10.0);
   assertEquals(velocity.dy, 16.5);
}

void TestVelocity::add()
{
   // SETUP
   Velocity velocity(10.0, 20.0);
   Acceleration acceleration(2.0, -4.0);

   // TEST
   velocity.add(acceleration, 3.0);

   // VERIFY
   assertEquals(velocity.dx, 16.0);
   assertEquals(velocity.dy, 8.0);
}

/*********************************************************
 * ADD : ZERO ACCELERATION (INERTIA)
 * Velocity should remain unaffected when acceleration is 0.
 *********************************************************/
void TestVelocity::add_zeroAcceleration()
{
   // SETUP
   Velocity velocity(12.0, -24.0);
   Acceleration zeroAccel(0.0, 0.0);

   // TEST
   velocity.add(zeroAccel, 10.0);

   // VERIFY
   assertEquals(velocity.dx, 12.0);
   assertEquals(velocity.dy, -24.0);
}

/*********************************************************
 * ADD : NEGATIVE ACCELERATION (DECELERATION)
 *********************************************************/
void TestVelocity::add_negative()
{
   // SETUP
   Velocity velocity(20.0, 30.0);
   Acceleration decel(-5.0, -10.0);

   // TEST
   velocity.add(decel, 2.0);

   // VERIFY
   assertEquals(velocity.dx, 10.0);
   assertEquals(velocity.dy, 10.0);
}

void TestVelocity::addAcceleration()
{
   // SETUP
   Velocity velocity(10.0, 20.0);
   Acceleration acceleration(2.0, -4.0);

   // TEST
   velocity.add(acceleration, 3.0);

   // VERIFY
   assertEquals(velocity.dx, 16.0);
   assertEquals(velocity.dy, 8.0);
}