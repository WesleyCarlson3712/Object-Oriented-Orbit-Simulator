/***********************************************************************
 * Source File:
 *    Test Ship : Test the Ship class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Ship
 ************************************************************************/

#include "testShip.h"
#include "uiDraw.h"
#include <cmath>
#include "projectile.h"

 /*****************************************************************
  * RUN
  * Run all the unit tests for Ship
  *****************************************************************/
void TestShip::run()
{
   construct_default();
   construct_nonDefault();
   setThrust();
   turn();
   thrust_method();
   update_coasting();
   update_thrusting();
   update_rotation();
   onCollision();
   fire_alive();
   fire_dead();
   draw_thrustOff();
   draw_thrustOn();

   report("Ship");
}

void TestShip::construct_default()
{
   // SETUP

   // TEST
   Ship ship;

   // VERIFY
   assertEquals(ship.radius, 10.0);
   assertEquals(ship.position.getMetersX(), 0.0);
   assertEquals(ship.position.getMetersY(), 42164000.0);
   assertEquals(ship.velocity.getDX(), -2100.0);
   assertEquals(ship.velocity.getDY(), 0.0);
   assertEquals(ship.orientation.getRadians(), 0.0);
   assertUnit(!ship.isThrusting());
   assertUnit(!ship.engine.isActive());
}

void TestShip::construct_nonDefault()
{
   // SETUP
   Position pos(100.0, 200.0);
   Velocity vel(300.0, 400.0);
   Angle angle(1.5);
   double rate = 0.05;

   // TEST
   Ship ship(pos, vel, angle, rate);

   // VERIFY
   assertEquals(ship.radius, 10.0);
   assertEquals(ship.position.getMetersX(), 100.0);
   assertEquals(ship.position.getMetersY(), 200.0);
   assertEquals(ship.velocity.getDX(), 300.0);
   assertEquals(ship.velocity.getDY(), 400.0);
   assertEquals(ship.orientation.getRadians(), 1.5);
   assertEquals(ship.rotationRate, 0.05);
   assertUnit(!ship.isThrusting());
}

void TestShip::setThrust()
{
   // SETUP
   Ship ship;

   // TEST
   ship.setThrust(true);
   bool afterEnable = ship.isThrusting();
   bool engineAfterEnable = ship.engine.isActive();
   ship.setThrust(false);
   bool afterDisable = ship.isThrusting();
   bool engineAfterDisable = ship.engine.isActive();

   // VERIFY
   assertUnit(afterEnable);
   assertUnit(engineAfterEnable);
   assertUnit(!afterDisable);
   assertUnit(!engineAfterDisable);
}

void TestShip::turn()
{
   // SETUP
   Ship ship;
   ship.orientation.setRadians(0.0);

   // TEST
   ship.turn(0.1);
   double afterRight = ship.orientation.getRadians();
   ship.turn(-0.3);
   double afterLeft = ship.orientation.getRadians();

   // VERIFY
   assertEqualsTolerance(afterRight, 0.1, 0.0001);
   assertEqualsTolerance(afterLeft, -0.2, 0.0001);
}

void TestShip::thrust_method()
{
   // SETUP
   Ship ship;
   ship.orientation.setRadians(0.0); // Facing straight up (+Y)
   ship.velocity = Velocity(0.0, 0.0);
   ship.setThrust(true);

   // TEST
   ship.thrust(2.0); // 2.0 m/s^2 * 2.0 s = 4.0 m/s in +Y

   // VERIFY
   assertEqualsTolerance(ship.velocity.getDX(), 0.0, 0.0001);
   assertEqualsTolerance(ship.velocity.getDY(), 4.0, 0.0001);
}

void TestShip::update_coasting()
{
   // SETUP: Ship coasting (thrust off) under gravity at geostationary orbit
   Ship ship;
   ship.position.setMeters(0.0, 42164000.0);
   ship.velocity = Velocity(0.0, 0.0);
   ship.orientation.setRadians(0.0);
   ship.setThrust(false);

   const double initialRadius = 42164000.0;
   const double gravity = 3.986004418e14 / (initialRadius * initialRadius);
   double time = 2.0;

   // TEST
   ship.update(time);

   // VERIFY
   double expectedY = initialRadius - 0.5 * gravity * (time * time);
   double expectedDY = -gravity * time;

   assertEqualsTolerance(ship.position.getMetersX(), 0.0, 0.0001);
   assertEqualsTolerance(ship.position.getMetersY(), expectedY, 0.01);
   assertEqualsTolerance(ship.velocity.getDX(), 0.0, 0.0001);
   assertEqualsTolerance(ship.velocity.getDY(), expectedDY, 0.001);
}

void TestShip::update_thrusting()
{
   // SETUP: Ship thrusting upward against gravity
   Ship ship;
   ship.position.setMeters(0.0, 42164000.0);
   ship.velocity = Velocity(0.0, 0.0);
   ship.orientation.setRadians(0.0); // facing +Y
   ship.setThrust(true);

   const double initialRadius = 42164000.0;
   const double gravity = 3.986004418e14 / (initialRadius * initialRadius);
   double netDDY = 2.0 - gravity; // Thrust is 2.0 upward (+Y), gravity is downward (-Y)
   double time = 2.0;

   // TEST
   ship.update(time);

   // VERIFY
   double expectedY = initialRadius + 0.5 * netDDY * (time * time);
   double expectedDY = netDDY * time;

   assertEqualsTolerance(ship.position.getMetersX(), 0.0, 0.0001);
   assertEqualsTolerance(ship.position.getMetersY(), expectedY, 0.01);
   assertEqualsTolerance(ship.velocity.getDX(), 0.0, 0.0001);
   assertEqualsTolerance(ship.velocity.getDY(), expectedDY, 0.001);
}

void TestShip::update_rotation()
{
   // SETUP
   Ship ship;
   ship.position.setMeters(0.0, 42164000.0);
   ship.velocity = Velocity(0.0, 0.0);
   ship.orientation.setRadians(0.0);
   ship.rotationRate = 0.05;
   ship.setThrust(false);

   // TEST
   ship.update(2.0);

   // VERIFY
   assertEqualsTolerance(ship.orientation.getRadians(), 0.10, 0.0001);
}

void TestShip::onCollision()
{
   // SETUP
   Ship ship;
   std::vector<SpaceObject*> spawned;

   // TEST
   ship.onCollision(spawned);

   // VERIFY
   assertUnit(!ship.isAlive());
   assertEquals(static_cast<int>(spawned.size()), 4);

   // TEARDOWN
   for (SpaceObject* pObject : spawned)
       delete pObject;
}

void TestShip::draw_thrustOff()
{
   // SETUP
   Ship ship;
   Position pt;
   ogstreamFake fake(pt);
   ship.setThrust(false);

   // TEST
   ship.draw(fake);

   // VERIFY
   assertUnit(fake.str().find("Ship") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestShip::draw_thrustOn()
{
   // SETUP
   Ship ship;
   Position pt;
   ogstreamFake fake(pt);
   ship.setThrust(true);

   // TEST
   ship.draw(fake);

   // VERIFY
   assertUnit(fake.str().find("Ship") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestShip::fire_alive()
{
    // SETUP
    Position start(1000.0, 42164000.0);
    Velocity startVelocity(100.0, 200.0);
    Ship ship(start, startVelocity, Angle(0.0), 0.0);
    const double pixelMeters = start.getZoom();

    // TEST
    Projectile* pProjectile = ship.fire();

    // VERIFY
    assertUnit(pProjectile != nullptr);
    if (pProjectile)
    {
        assertEqualsTolerance(
            pProjectile->getPosition().getMetersY(),
            42164000.0 + 19.0 * pixelMeters, 0.001);
        assertEqualsTolerance(
            pProjectile->getVelocity().getDY(), 9200.0, 0.001);
    }

    // TEARDOWN
    delete pProjectile;
}

void TestShip::fire_dead()
{
    // SETUP
    Ship ship;
    ship.destroy();

    // TEST
    Projectile* pProjectile = ship.fire();

    // VERIFY
    assertUnit(pProjectile == nullptr);

    // TEARDOWN
    delete pProjectile;
}