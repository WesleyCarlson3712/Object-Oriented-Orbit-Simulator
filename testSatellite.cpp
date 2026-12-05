/***********************************************************************
 * Source File:
 *    Test Satellite : Test the Satellite class and its subclasses
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Satellite, acting as a test double.
 ************************************************************************/

#include "testSatellite.h"
#include "uiDraw.h"
#include "sputnik.h"
#include "gps.h"
#include "hubble.h"
#include "crewDragon.h"
#include "starlink.h"
#include <cmath>

TestSatellite::TestSatellite() :
   Satellite(Position(0.0, 42164000.0),
             Velocity(-3100.0, 0.0),
             Angle(-Angle::PI / 2.0),
             0.0)
{
}

TestSatellite::TestSatellite(const Position& position,
                             const Velocity& velocity,
                             const Angle& orientation,
                             double rotationRate) :
   Satellite(position, velocity, orientation, rotationRate)
{
}

void TestSatellite::draw(ogstream& out)
{
   out.drawGPS(position, orientation.getRadians());
}

void TestSatellite::breakApart(std::vector<SpaceObject*>& spawned)
{
   (void)spawned;
}

void TestSatellite::run()
{
   testConstruct_default();
   testUpdate();
   testUpdate_stationaryFall();
   testMakeDefunct();
   testMakeDefunct_spinsOnUpdate();
   testBreakApart();
   testOnCollision();
   testDraw();

   // Polymorphic satellite subtype tests
   testSputnik();
   testGPS();
   testHubble();
   testCrewDragon();
   testStarlink();

   report("Satellite");
}

void TestSatellite::testConstruct_default()
{
   // SETUP
   Position pos(0.0, 42164000.0);
   Velocity vel(-3100.0, 0.0);
   Angle orient(-Angle::PI / 2.0);

   // TEST
   TestSatellite satellite(pos, vel, orient, 0.0);

   // VERIFY
   assertUnit(!satellite.defunct);
   assertEquals(satellite.position.getMetersX(), 0.0);
   assertEquals(satellite.position.getMetersY(), 42164000.0);
   assertEquals(satellite.velocity.getDX(), -3100.0);
   assertEquals(satellite.velocity.getDY(), 0.0);
   assertEquals(satellite.orientation.getRadians(), -Angle::PI / 2.0);
}

void TestSatellite::testUpdate()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(-3100.0, 0.0),
      Angle(-Angle::PI / 2.0),
      0.0);
   const double earthGravitationalParameter = 3.986004418e14;
   const double initialRadius = 42164000.0;
   const double gravity =
      earthGravitationalParameter /
      (initialRadius * initialRadius);

   // TEST
   satellite.update(1.0);

   // VERIFY
   const double expectedX = -3100.0;
   const double expectedY = initialRadius - 0.5 * gravity;
   const double expectedDY = -gravity;

   assertEqualsTolerance(satellite.position.getMetersX(), expectedX, 0.0001);
   assertEqualsTolerance(satellite.position.getMetersY(), expectedY, 0.0001);
   assertEqualsTolerance(satellite.velocity.getDX(), -3100.0, 0.0001);
   assertEqualsTolerance(satellite.velocity.getDY(), expectedDY, 0.0001);
   assertEquals(satellite.orientation.getRadians(), -Angle::PI / 2.0);
}

void TestSatellite::testUpdate_stationaryFall()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(0.0, 0.0),
      Angle(0.0),
      0.0);
   const double earthGravitationalParameter = 3.986004418e14;
   const double initialRadius = 42164000.0;
   const double gravity =
      earthGravitationalParameter /
      (initialRadius * initialRadius);

   // TEST
   satellite.update(2.0);

   // VERIFY
   const double expectedY = initialRadius - 0.5 * gravity * 4.0;
   const double expectedDY = -gravity * 2.0;

   assertEqualsTolerance(satellite.position.getMetersX(), 0.0, 0.0001);
   assertEqualsTolerance(satellite.position.getMetersY(), expectedY, 0.001);
   assertEqualsTolerance(satellite.velocity.getDX(), 0.0, 0.0001);
   assertEqualsTolerance(satellite.velocity.getDY(), expectedDY, 0.001);
}

void TestSatellite::testMakeDefunct()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(-3100.0, 0.0),
      Angle(-Angle::PI / 2.0),
      0.0);

   // TEST
   satellite.makeDefunct();

   // VERIFY
   assertUnit(satellite.defunct);
   assertUnit(satellite.isDefunct());
   assertEqualsTolerance(
      std::abs(satellite.uncontrolledRotationRate),
      Satellite::UNCONTROLLED_SPIN_SPEED,
      0.000001);
   assertEquals(satellite.rotationRate, satellite.uncontrolledRotationRate);
}

void TestSatellite::testMakeDefunct_spinsOnUpdate()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(-3100.0, 0.0),
      Angle(0.0),
      0.0);
   satellite.makeDefunct();
   double expectedAngle = satellite.uncontrolledRotationRate * 48.0;

   // TEST
   satellite.update(48.0);

   // VERIFY
   assertEqualsTolerance(
      satellite.getOrientation().getRadians(),
      expectedAngle,
      0.00001);
}

void TestSatellite::testBreakApart()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(-3100.0, 0.0),
      Angle(-Angle::PI / 2.0),
      0.0);
   std::vector<SpaceObject*> parts;

   // TEST
   satellite.breakApart(parts);

   // VERIFY
   assertUnit(parts.empty());
}

void TestSatellite::testOnCollision()
{
   // SETUP
   TestSatellite satellite(
      Position(0.0, 42164000.0),
      Velocity(-3100.0, 0.0),
      Angle(-Angle::PI / 2.0),
      0.0);
   std::vector<SpaceObject*> spawned;

   // TEST
   satellite.onCollision(spawned);

   // VERIFY
   assertUnit(!satellite.isAlive());
   assertUnit(spawned.empty());
}

void TestSatellite::testDraw()
{
   // SETUP
   TestSatellite satellite(
      Position(100.0, 200.0),
      Velocity(-3100.0, 0.0),
      Angle(0.5),
      0.0);
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   satellite.draw(fake);

   // VERIFY
   assertUnit(fake.str().find("GPS") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

/*********************************************************
 * SUBCLASS TEST : SPUTNIK
 *********************************************************/
void TestSatellite::testSputnik()
{
   // SETUP
   Sputnik sputnik;
   Position pt;
   ogstreamFake fake(pt);
   std::vector<SpaceObject*> parts;

   // TEST
   sputnik.draw(fake);
   sputnik.breakApart(parts);

   // VERIFY
   assertUnit(sputnik.isAlive());
   assertEquals(sputnik.getRadius(), 4.0);
   assertUnit(fake.str().find("Sputnik") != std::string::npos);
   assertEquals(static_cast<int>(parts.size()), 4);
   for (SpaceObject* pFrag : parts)
      assertEquals(pFrag->getRadius(), 2.0);

   // TEARDOWN
   fake.str("");
   for (SpaceObject* pFrag : parts)
      delete pFrag;
}

/*********************************************************
 * SUBCLASS TEST : GPS
 *********************************************************/
void TestSatellite::testGPS()
{
   // SETUP
   GPS gps;
   Position pt;
   ogstreamFake fake(pt);
   std::vector<SpaceObject*> parts;
   double initialOrientation = gps.getOrientation().getRadians();

   // TEST
   gps.draw(fake);
   gps.breakApart(parts);
   gps.update(48.0);

   // VERIFY
   assertUnit(gps.isAlive());
   assertEquals(gps.getRadius(), 12.0);
   assertUnit(fake.str().find("GPS") != std::string::npos);
   assertEquals(static_cast<int>(parts.size()), 5);
   assertEquals(parts[0]->getRadius(), 7.0);
   assertEquals(parts[1]->getRadius(), 8.0);
   assertEquals(parts[2]->getRadius(), 8.0);
   assertEquals(parts[3]->getRadius(), 2.0);
   assertEquals(parts[4]->getRadius(), 2.0);
   assertEqualsTolerance(
      gps.getOrientation().getRadians(),
      initialOrientation + GPS::GPS_ROTATION_RATE * 48.0,
      0.0001);

   // TEARDOWN
   fake.str("");
   for (SpaceObject* pPart : parts)
      delete pPart;
}

/*********************************************************
 * SUBCLASS TEST : HUBBLE
 *********************************************************/
void TestSatellite::testHubble()
{
   // SETUP
   Hubble hubble;
   Position pt;
   ogstreamFake fake(pt);
   std::vector<SpaceObject*> parts;

   // TEST
   hubble.draw(fake);
   hubble.breakApart(parts);

   // VERIFY
   assertUnit(hubble.isAlive());
   assertEquals(hubble.getRadius(), 10.0);
   assertUnit(fake.str().find("Hubble") != std::string::npos);
   assertEquals(static_cast<int>(parts.size()), 4);
   assertEquals(parts[0]->getRadius(), 10.0);
   assertEquals(parts[1]->getRadius(), 7.0);
   assertEquals(parts[2]->getRadius(), 8.0);
   assertEquals(parts[3]->getRadius(), 8.0);

   // TEARDOWN
   fake.str("");
   for (SpaceObject* pPart : parts)
      delete pPart;
}

/*********************************************************
 * SUBCLASS TEST : CREW DRAGON
 *********************************************************/
void TestSatellite::testCrewDragon()
{
   // SETUP
   CrewDragon dragon;
   Position pt;
   ogstreamFake fake(pt);
   std::vector<SpaceObject*> parts;

   // TEST
   dragon.draw(fake);
   dragon.breakApart(parts);

   // VERIFY
   assertUnit(dragon.isAlive());
   assertEquals(dragon.getRadius(), 7.0);
   assertUnit(fake.str().find("CrewDragon") != std::string::npos);
   assertEquals(static_cast<int>(parts.size()), 5);
   assertEquals(parts[0]->getRadius(), 6.0);
   assertEquals(parts[1]->getRadius(), 6.0);
   assertEquals(parts[2]->getRadius(), 6.0);
   assertEquals(parts[3]->getRadius(), 2.0);
   assertEquals(parts[4]->getRadius(), 2.0);

   // TEARDOWN
   fake.str("");
   for (SpaceObject* pPart : parts)
      delete pPart;
}

/*********************************************************
 * SUBCLASS TEST : STARLINK
 *********************************************************/
void TestSatellite::testStarlink()
{
   // SETUP
   Starlink starlink;
   Position pt;
   ogstreamFake fake(pt);
   std::vector<SpaceObject*> parts;

   // TEST
   starlink.draw(fake);
   starlink.breakApart(parts);

   // VERIFY
   assertUnit(starlink.isAlive());
   assertEquals(starlink.getRadius(), 6.0);
   assertUnit(fake.str().find("Starlink") != std::string::npos);
   assertEquals(static_cast<int>(parts.size()), 4);
   assertEquals(parts[0]->getRadius(), 2.0);
   assertEquals(parts[1]->getRadius(), 4.0);
   assertEquals(parts[2]->getRadius(), 2.0);
   assertEquals(parts[3]->getRadius(), 2.0);

   // TEARDOWN
   fake.str("");
   for (SpaceObject* pPart : parts)
      delete pPart;
}
