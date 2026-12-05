/***********************************************************************
 * Source File:
 *    Test SatellitePart : Test the SatellitePart base class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All unit tests for SatellitePart, acting as a test double.
 ************************************************************************/

#include "testSatellitePart.h"
#include "uiDraw.h"
#include "gps.h"
#include "hubble.h"
#include "crewDragon.h"
#include "starlink.h"
#include <cmath>

TestSatellitePart::TestSatellitePart() :
   SatellitePart()
{
}

TestSatellitePart::TestSatellitePart(const SpaceObject& parent,
   const Angle& kickDirection,
   double radius,
   int fragmentCount) :
   SatellitePart(parent, kickDirection, radius, fragmentCount)
{
}

TestSatellitePart::TestSatellitePart(const Position& parentPosition,
   const Velocity& parentVelocity,
   const Angle& kickDirection,
   double kickSpeed,
   double radius,
   int fragmentCount,
   double spinRate) :
   SatellitePart(parentPosition, parentVelocity, kickDirection,
      kickSpeed, radius, fragmentCount, spinRate)
{
}

void TestSatellitePart::draw(ogstream& out)
{
   out.drawGPSCenter(position, orientation.getRadians());
}

void TestSatellitePart::run()
{
   testConstruct_default();
   testConstruct_fromParent();
   testConstruct_deterministic();
   testUpdate_gravityAndNonExpiring();
   testDestroy();
   testOnCollision();
   testDraw();

   // Concrete part subclass tests
   testGPSParts();
   testHubbleParts();
   testCrewDragonParts();
   testStarlinkParts();

   report("SatellitePart");
}

void TestSatellitePart::testConstruct_default()
{
   // SETUP

   // TEST
   TestSatellitePart part;

   // VERIFY
   assertUnit(part.isAlive());
   assertEquals(part.getRadius(), 0.0);
   assertEquals(part.getFragmentCount(), 0);
}

void TestSatellitePart::testConstruct_fromParent()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   TestSatellitePart parent;
   parent.position.setMeters(0.0, 26560000.0);
   parent.velocity = Velocity(-3880.0, 0.0);
   Angle kickDir(Angle::PI / 2.0); // Facing +X

   // TEST
   TestSatellitePart part(parent, kickDir, 8.0, 3);

   // VERIFY
   assertUnit(part.isAlive());
   assertEquals(part.getRadius(), 8.0);
   assertEquals(part.getFragmentCount(), 3);
   // (radius 8 + 4) = 12 pixels along +X at 1000 m/px = +12000 m
   assertEqualsTolerance(part.getPosition().getMetersX(), 12000.0, 0.01);
   assertEqualsTolerance(part.getPosition().getMetersY(), 26560000.0, 0.01);
   // Kick speed in [5000, 9000] added to parent dx = -3880
   double addedDX = part.getVelocity().getDX() - (-3880.0);
   assertUnit(addedDX >= SatellitePart::MIN_KICK_SPEED &&
      addedDX <= SatellitePart::MAX_KICK_SPEED);
   assertEqualsTolerance(part.getVelocity().getDY(), 0.0, 0.01);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSatellitePart::testConstruct_deterministic()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Position parentPos(1000000.0, 20000000.0);
   Velocity parentVel(100.0, -200.0);
   Angle kickDir(0.0); // Straight up (+Y)

   // TEST
   TestSatellitePart part(parentPos, parentVel, kickDir, 6000.0, 7.0, 4, 0.01);

   // VERIFY
   assertEquals(part.getRadius(), 7.0);
   assertEquals(part.getFragmentCount(), 4);
   // (radius 7 + 4) = 11 pixels along +Y at 1000 m/px = +11000 m
   assertEqualsTolerance(part.getPosition().getMetersX(), 1000000.0, 0.01);
   assertEqualsTolerance(part.getPosition().getMetersY(), 20011000.0, 0.01);
   assertEqualsTolerance(part.getVelocity().getDX(), 100.0, 0.01);
   assertEqualsTolerance(part.getVelocity().getDY(), 5800.0, 0.01);
   assertEquals(part.rotationRate, 0.01);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSatellitePart::testUpdate_gravityAndNonExpiring()
{
   // SETUP
   TestSatellitePart part(
      Position(0.0, 42164000.0),
      Velocity(0.0, 0.0),
      Angle(0.0),
      0.0,
      7.0,
      3,
      0.001);
   const double initialY = part.getPosition().getMetersY();

   // TEST: Advance 150 frames (longer than any fragment/projectile lifetime)
   for (int i = 0; i < 150; ++i)
      part.update(1.0);

   // VERIFY: Part falls under gravity, rotates, and never expires
   assertUnit(part.isAlive());
   assertUnit(part.getPosition().getMetersY() < initialY);
   assertUnit(part.getVelocity().getDY() < 0.0);
   assertEqualsTolerance(part.getOrientation().getRadians(), 0.15, 0.0001);
}

void TestSatellitePart::testDestroy()
{
   // SETUP
   TestSatellitePart part;
   part.position.setMeters(0.0, 26560000.0);
   part.fragmentCount = 3;
   std::vector<SpaceObject*> spawned;

   // TEST
   part.destroy(spawned);

   // VERIFY
   assertUnit(!part.isAlive());
   assertEquals(part.getFragmentCount(), 3);
   assertEquals(static_cast<int>(spawned.size()), 3);
   for (SpaceObject* pFrag : spawned)
      assertEquals(pFrag->getRadius(), 2.0);

   // TEARDOWN
   for (SpaceObject* pFrag : spawned)
      delete pFrag;
}

void TestSatellitePart::testOnCollision()
{
   // SETUP
   TestSatellitePart part;
   part.position.setMeters(0.0, 26560000.0);
   part.fragmentCount = 2;
   std::vector<SpaceObject*> spawned;

   // TEST
   part.onCollision(spawned);

   // VERIFY
   assertUnit(!part.isAlive());
   assertEquals(static_cast<int>(spawned.size()), 2);
   for (SpaceObject* pFrag : spawned)
      assertEquals(pFrag->getRadius(), 2.0);

   // TEARDOWN
   for (SpaceObject* pFrag : spawned)
      delete pFrag;
}

void TestSatellitePart::testDraw()
{
   // SETUP
   TestSatellitePart part;
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   part.draw(fake);

   // VERIFY
   assertUnit(fake.str().find("GPSCenter") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestSatellitePart::testGPSParts()
{
   // SETUP
   TestSatellitePart parent;
   parent.position.setMeters(0.0, 26560000.0);
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   GPSCenter center(parent, Angle(0.0));
   GPSLeft left(parent, Angle(Angle::PI / 2.0));
   GPSRight right(parent, Angle(-Angle::PI / 2.0));
   center.draw(fake);
   left.draw(fake);
   right.draw(fake);

   // VERIFY
   assertEquals(center.getRadius(), 7.0);
   assertEquals(center.getFragmentCount(), 3);
   assertEquals(left.getRadius(), 8.0);
   assertEquals(left.getFragmentCount(), 3);
   assertEquals(right.getRadius(), 8.0);
   assertEquals(right.getFragmentCount(), 3);
   assertUnit(fake.str().find("GPSCenter") != std::string::npos);
   assertUnit(fake.str().find("GPSLeft") != std::string::npos);
   assertUnit(fake.str().find("GPSRight") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestSatellitePart::testHubbleParts()
{
   // SETUP
   TestSatellitePart parent;
   parent.position.setMeters(0.0, -42164000.0);
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   HubbleTelescope telescope(parent, Angle(0.0));
   HubbleComputer computer(parent, Angle(Angle::PI));
   HubbleLeft left(parent, Angle(Angle::PI / 2.0));
   HubbleRight right(parent, Angle(-Angle::PI / 2.0));
   telescope.draw(fake);
   computer.draw(fake);
   left.draw(fake);
   right.draw(fake);

   // VERIFY
   assertEquals(telescope.getRadius(), 10.0);
   assertEquals(telescope.getFragmentCount(), 3);
   assertEquals(computer.getRadius(), 7.0);
   assertEquals(computer.getFragmentCount(), 2);
   assertEquals(left.getRadius(), 8.0);
   assertEquals(left.getFragmentCount(), 2);
   assertEquals(right.getRadius(), 8.0);
   assertEquals(right.getFragmentCount(), 2);
   assertUnit(fake.str().find("HubbleTelescope") != std::string::npos);
   assertUnit(fake.str().find("HubbleComputer") != std::string::npos);
   assertUnit(fake.str().find("HubbleLeft") != std::string::npos);
   assertUnit(fake.str().find("HubbleRight") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestSatellitePart::testCrewDragonParts()
{
   // SETUP
   TestSatellitePart parent;
   parent.position.setMeters(0.0, 8000000.0);
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   CrewDragonCenter center(parent, Angle(0.0));
   CrewDragonLeft left(parent, Angle(Angle::PI / 2.0));
   CrewDragonRight right(parent, Angle(-Angle::PI / 2.0));
   center.draw(fake);
   left.draw(fake);
   right.draw(fake);

   // VERIFY
   assertEquals(center.getRadius(), 6.0);
   assertEquals(center.getFragmentCount(), 4);
   assertEquals(left.getRadius(), 6.0);
   assertEquals(left.getFragmentCount(), 2);
   assertEquals(right.getRadius(), 6.0);
   assertEquals(right.getFragmentCount(), 2);
   assertUnit(fake.str().find("CrewDragonCenter") != std::string::npos);
   assertUnit(fake.str().find("CrewDragonLeft") != std::string::npos);
   assertUnit(fake.str().find("CrewDragonRight") != std::string::npos);

   // TEARDOWN
   fake.str("");
}

void TestSatellitePart::testStarlinkParts()
{
   // SETUP
   TestSatellitePart parent;
   parent.position.setMeters(0.0, -13020000.0);
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   StarlinkBody body(parent, Angle(0.0));
   StarlinkArray array(parent, Angle(Angle::PI));
   body.draw(fake);
   array.draw(fake);

   // VERIFY
   assertEquals(body.getRadius(), 2.0);
   assertEquals(body.getFragmentCount(), 3);
   assertEquals(array.getRadius(), 4.0);
   assertEquals(array.getFragmentCount(), 3);
   assertUnit(fake.str().find("StarlinkBody") != std::string::npos);
   assertUnit(fake.str().find("StarlinkArray") != std::string::npos);

   // TEARDOWN
   fake.str("");
}