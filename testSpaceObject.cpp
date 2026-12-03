/***********************************************************************
 * Source File:
 *    Test SpaceObject : Test the SpaceObject class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for SpaceObject, acting as a test double.
 ************************************************************************/

#include "testSpaceObject.h"
#include <cmath>

void TestSpaceObject::update(double time)
{
   Acceleration acceleration = computeGravity();
   updatePosition(acceleration, time);
   updateVelocity(acceleration, time);
   updateRotation(time);
}

void TestSpaceObject::draw(ogstream&)
{
}

void TestSpaceObject::run()
{
   construct_default();
   testDestroy();
   testOnCollision();
   testRotate();
   testUpdateRotation();
   testCollidesWith();

   // Physics: Inertia
   testInertia_constantVelocity();
   testInertia_atRest();

   // Physics: Position
   testUpdatePosition_combined();
   testUpdatePosition_zeroVelocity();
   testUpdatePosition_zeroAcceleration();
   testUpdatePosition_negative();

   // Physics: Velocity
   testUpdateVelocity_combined();
   testUpdateVelocity_zeroAcceleration();
   testUpdateVelocity_deceleration();
   testUpdateVelocity_negative();

   // Physics: Gravity
   testComputeGravity_nearSurface();
   testComputeGravity_geostationaryY();
   testComputeGravity_geostationaryX();
   testComputeGravity_negativeQuadrant();
   testComputeGravity_diagonal();

   // Physics: Full Simulation Step
   testUpdate_fullStep();

   report("SpaceObject");
}

void TestSpaceObject::construct_default()
{
   // SETUP

   // TEST
   TestSpaceObject object;

   // VERIFY
   assertEquals(object.position.getMetersX(), 0.0);
   assertEquals(object.position.getMetersY(), 0.0);
   assertEquals(object.velocity.getDX(), 0.0);
   assertEquals(object.velocity.getDY(), 0.0);
   assertEquals(object.radius, 0.0);
   assertUnit(object.alive);
   assertEquals(object.orientation.getRadians(), 0.0);
   assertEquals(object.rotationRate, 0.0);
}

void TestSpaceObject::testDestroy()
{
   // SETUP
   TestSpaceObject object;

   // TEST
   object.destroy();

   // VERIFY
   assertUnit(!object.isAlive());
}

void TestSpaceObject::testOnCollision()
{
   // SETUP
   TestSpaceObject object;
   std::vector<SpaceObject*> spawned;

   // TEST
   object.onCollision(spawned);

   // VERIFY
   assertUnit(!object.isAlive());
   assertUnit(spawned.empty());
}

void TestSpaceObject::testRotate()
{
   // SETUP
   TestSpaceObject object;

   // TEST
   object.rotate(0.75);

   // VERIFY
   assertEquals(object.getOrientation().getRadians(), 0.75);
}

void TestSpaceObject::testUpdateRotation()
{
   // SETUP
   TestSpaceObject object;
   object.rotationRate = 0.5;

   // TEST
   object.updateRotation(4.0);

   // VERIFY
   assertEquals(object.getOrientation().getRadians(), 2.0);
}

void TestSpaceObject::testCollidesWith()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   TestSpaceObject first;
   TestSpaceObject second;
   first.position.setMeters(0.0, 0.0);
   second.position.setMeters(7000.0, 0.0); // 7 pixels apart
   first.radius = 5.0;                     // 5 pixels
   second.radius = 3.0;                    // 3 pixels (sum = 8 pixels = 8000 m)

   // TEST
   bool overlaps = first.collidesWith(second);
   second.position.setMeters(9000.0, 0.0); // 9 pixels apart
   bool separated = first.collidesWith(second);

   // VERIFY
   assertUnit(overlaps);
   assertUnit(!separated);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

/*********************************************************
 * INERTIA : CONSTANT VELOCITY
 * Newton's 1st Law: An object in motion continues in motion
 * with constant velocity when acceleration is zero.
 *********************************************************/
void TestSpaceObject::testInertia_constantVelocity()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(100.0, 200.0);
   object.velocity = Velocity(15.0, -25.0);
   Acceleration zeroAccel(0.0, 0.0);

   // TEST
   object.updatePosition(zeroAccel, 4.0);
   object.updateVelocity(zeroAccel, 4.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), 160.0);
   assertEquals(object.position.getMetersY(), 100.0);
   assertEquals(object.velocity.getDX(), 15.0);
   assertEquals(object.velocity.getDY(), -25.0);
}

/*********************************************************
 * INERTIA : AT REST
 * Newton's 1st Law: An object at rest remains at rest
 * when acceleration is zero.
 *********************************************************/
void TestSpaceObject::testInertia_atRest()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(50.0, -50.0);
   object.velocity = Velocity(0.0, 0.0);
   Acceleration zeroAccel(0.0, 0.0);

   // TEST
   object.updatePosition(zeroAccel, 10.0);
   object.updateVelocity(zeroAccel, 10.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), 50.0);
   assertEquals(object.position.getMetersY(), -50.0);
   assertEquals(object.velocity.getDX(), 0.0);
   assertEquals(object.velocity.getDY(), 0.0);
}

/*********************************************************
 * POSITION : COMBINED
 * x = x0 + v*t + 0.5*a*t^2
 *********************************************************/
void TestSpaceObject::testUpdatePosition_combined()
{
   // SETUP
   TestSpaceObject object;
   object.velocity = Velocity(10.0, 20.0);
   Acceleration acceleration(2.0, 4.0);

   // TEST
   object.updatePosition(acceleration, 3.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), 39.0);
   assertEquals(object.position.getMetersY(), 78.0);
}

/*********************************************************
 * POSITION : ZERO INITIAL VELOCITY
 * Position changes solely from acceleration.
 *********************************************************/
void TestSpaceObject::testUpdatePosition_zeroVelocity()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(0.0, 0.0);
   object.velocity = Velocity(0.0, 0.0);
   Acceleration acceleration(4.0, -6.0);

   // TEST
   object.updatePosition(acceleration, 3.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), 18.0);
   assertEquals(object.position.getMetersY(), -27.0);
}

/*********************************************************
 * POSITION : ZERO ACCELERATION
 * Position changes solely from velocity (linear motion).
 *********************************************************/
void TestSpaceObject::testUpdatePosition_zeroAcceleration()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(5.0, 10.0);
   object.velocity = Velocity(10.0, 20.0);
   Acceleration acceleration(0.0, 0.0);

   // TEST
   object.updatePosition(acceleration, 3.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), 35.0);
   assertEquals(object.position.getMetersY(), 70.0);
}

/*********************************************************
 * POSITION : NEGATIVE COMPONENTS
 * Handles negative initial velocity and negative acceleration.
 *********************************************************/
void TestSpaceObject::testUpdatePosition_negative()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(0.0, 0.0);
   object.velocity = Velocity(-10.0, -20.0);
   Acceleration acceleration(-2.0, -4.0);

   // TEST
   object.updatePosition(acceleration, 2.0);

   // VERIFY
   assertEquals(object.position.getMetersX(), -24.0);
   assertEquals(object.position.getMetersY(), -48.0);
}

/*********************************************************
 * VELOCITY : COMBINED
 * v = v0 + a*t
 *********************************************************/
void TestSpaceObject::testUpdateVelocity_combined()
{
   // SETUP
   TestSpaceObject object;
   object.velocity = Velocity(10.0, 20.0);
   Acceleration acceleration(2.0, -4.0);

   // TEST
   object.updateVelocity(acceleration, 3.0);

   // VERIFY
   assertEquals(object.velocity.getDX(), 16.0);
   assertEquals(object.velocity.getDY(), 8.0);
}

/*********************************************************
 * VELOCITY : ZERO ACCELERATION
 * Velocity remains unchanged.
 *********************************************************/
void TestSpaceObject::testUpdateVelocity_zeroAcceleration()
{
   // SETUP
   TestSpaceObject object;
   object.velocity = Velocity(15.0, -30.0);
   Acceleration zeroAccel(0.0, 0.0);

   // TEST
   object.updateVelocity(zeroAccel, 5.0);

   // VERIFY
   assertEquals(object.velocity.getDX(), 15.0);
   assertEquals(object.velocity.getDY(), -30.0);
}

/*********************************************************
 * VELOCITY : DECELERATION TO ZERO
 * Deceleration bringing velocity exactly to rest.
 *********************************************************/
void TestSpaceObject::testUpdateVelocity_deceleration()
{
   // SETUP
   TestSpaceObject object;
   object.velocity = Velocity(20.0, 40.0);
   Acceleration acceleration(-5.0, -10.0);

   // TEST
   object.updateVelocity(acceleration, 4.0);

   // VERIFY
   assertEquals(object.velocity.getDX(), 0.0);
   assertEquals(object.velocity.getDY(), 0.0);
}

/*********************************************************
 * VELOCITY : NEGATIVE INITIAL AND NEGATIVE ACCELERATION
 *********************************************************/
void TestSpaceObject::testUpdateVelocity_negative()
{
   // SETUP
   TestSpaceObject object;
   object.velocity = Velocity(-10.0, 5.0);
   Acceleration acceleration(-3.0, 2.0);

   // TEST
   object.updateVelocity(acceleration, 2.0);

   // VERIFY
   assertEquals(object.velocity.getDX(), -16.0);
   assertEquals(object.velocity.getDY(), 9.0);
}

/*********************************************************
 * GRAVITY : NEAR EARTH SURFACE
 * Radius = 6,378,000 m -> g ~ 9.798 m/s^2 directed down
 *********************************************************/
void TestSpaceObject::testComputeGravity_nearSurface()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(0.0, 6378000.0);

   // TEST
   Acceleration acceleration = object.computeGravity();

   // VERIFY
   assertEqualsTolerance(acceleration.getDDX(), 0.0, 0.0001);
   assertEqualsTolerance(acceleration.getDDY(), -9.7987, 0.01);
}

/*********************************************************
 * GRAVITY : GEOSTATIONARY ORBIT (POSITIVE Y)
 * Radius = 42,164,000 m -> g ~ 0.2242 m/s^2 directed down
 *********************************************************/
void TestSpaceObject::testComputeGravity_geostationaryY()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(0.0, 42164000.0);

   // TEST
   Acceleration acceleration = object.computeGravity();

   // VERIFY
   assertEqualsTolerance(acceleration.getDDX(), 0.0, 0.00001);
   assertEqualsTolerance(acceleration.getDDY(), -0.22421, 0.0001);
}

/*********************************************************
 * GRAVITY : GEOSTATIONARY ORBIT (POSITIVE X)
 * Radius = 42,164,000 m -> g ~ 0.2242 m/s^2 directed left
 *********************************************************/
void TestSpaceObject::testComputeGravity_geostationaryX()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(42164000.0, 0.0);

   // TEST
   Acceleration acceleration = object.computeGravity();

   // VERIFY
   assertEqualsTolerance(acceleration.getDDX(), -0.22421, 0.0001);
   assertEqualsTolerance(acceleration.getDDY(), 0.0, 0.00001);
}

/*********************************************************
 * GRAVITY : NEGATIVE QUADRANTS
 * Gravity points inward toward Earth center (0, 0)
 *********************************************************/
void TestSpaceObject::testComputeGravity_negativeQuadrant()
{
   // SETUP
   TestSpaceObject objectX;
   objectX.position.setMeters(-42164000.0, 0.0);
   TestSpaceObject objectY;
   objectY.position.setMeters(0.0, -42164000.0);

   // TEST
   Acceleration accelX = objectX.computeGravity();
   Acceleration accelY = objectY.computeGravity();

   // VERIFY
   assertEqualsTolerance(accelX.getDDX(), 0.22421, 0.0001);
   assertEqualsTolerance(accelX.getDDY(), 0.0, 0.00001);
   assertEqualsTolerance(accelY.getDDX(), 0.0, 0.00001);
   assertEqualsTolerance(accelY.getDDY(), 0.22421, 0.0001);
}

/*********************************************************
 * GRAVITY : DIAGONAL (3-4-5 RIGHT TRIANGLE)
 * Position = (30,000,000, 40,000,000) -> distance = 50,000,000 m
 * Total g = 0.15944 m/s^2, ddx = -0.09566, ddy = -0.12755
 *********************************************************/
void TestSpaceObject::testComputeGravity_diagonal()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(30000000.0, 40000000.0);

   // TEST
   Acceleration acceleration = object.computeGravity();

   // VERIFY
   assertEqualsTolerance(acceleration.getDDX(), -0.09566, 0.0001);
   assertEqualsTolerance(acceleration.getDDY(), -0.12755, 0.0001);
}

/*********************************************************
 * FULL SIMULATION STEP
 * Verify position, velocity, and rotation update harmoniously
 * through one full step of physics.
 *********************************************************/
void TestSpaceObject::testUpdate_fullStep()
{
   // SETUP
   TestSpaceObject object;
   object.position.setMeters(0.0, 42164000.0);
   object.velocity = Velocity(-3100.0, 0.0);
   object.rotationRate = 0.05;

   // TEST
   object.update(1.0);

   // VERIFY
   const double expectedX = -3100.0;
   const double expectedY = 42164000.0 - 0.5 * 0.22420958;
   const double expectedDY = -0.22420958;

   assertEqualsTolerance(object.position.getMetersX(), expectedX, 0.001);
   assertEqualsTolerance(object.position.getMetersY(), expectedY, 0.001);
   assertEqualsTolerance(object.velocity.getDX(), -3100.0, 0.001);
   assertEqualsTolerance(object.velocity.getDY(), expectedDY, 0.001);
   assertEqualsTolerance(object.getOrientation().getRadians(), 0.05, 0.00001);
}