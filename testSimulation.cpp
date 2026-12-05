/***********************************************************************
 * Source File:
 *    Test Simulation : Test the Simulation class and collision detection
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Isolated unit tests for Simulation collision detection,
 *    debris spawning, and inactive object cleanup.
 ************************************************************************/

#include "testSimulation.h"
#include "projectile.h"
#include "sputnik.h"
#include "gps.h"

namespace
{
   /*********************************************
    * CollisionDouble
    * Lightweight SpaceObject test double for isolated
    * collision, spawning, and deletion verification.
    *********************************************/
   class CollisionDouble : public SpaceObject
   {
   public:
      CollisionDouble(const Position& pos,
         double rad,
         int spawnOnHit = 0,
         int* pDeletedCounter = nullptr) :
         SpaceObject(),
         spawnOnHit(spawnOnHit),
         pDeletedCounter(pDeletedCounter)
      {
         position = pos;
         radius = rad;
      }

      ~CollisionDouble() override
      {
         if (pDeletedCounter)
            (*pDeletedCounter)++;
      }

      void update(double time) override { (void)time; }
      void draw(ogstream& out) override { (void)out; }

      void onCollision(std::vector<SpaceObject*>& spawned) override
      {
         destroy();
         for (int i = 0; i < spawnOnHit; ++i)
            spawned.push_back(new CollisionDouble(position, 2.0, 0, nullptr));
      }

   private:
      int spawnOnHit;
      int* pDeletedCounter;
   };
}

/*****************************************************************
 * RUN
 * Run all unit tests for Simulation
 *****************************************************************/
void TestSimulation::run()
{
   construct_empty();
   construct_default();
   addObject();
   collidesWithEarth_outside();
   collidesWithEarth_inside();
   handleCollisions_noOverlap();
   handleCollisions_twoObjects();
   handleCollisions_objectHitsEarth();
   handleCollisions_shipHitsObject();
   handleCollisions_shipHitsEarth();
   handleCollisions_projectileHitsSatellite();
   handleCollisions_projectileHitsPart();
   removeInactive();

   report("Simulation");
}

void TestSimulation::construct_empty()
{
   // SETUP

   // TEST
   Simulation sim(false);

   // VERIFY
   assertEquals(static_cast<int>(sim.objects.size()), 0);
   assertEquals(static_cast<int>(sim.stars.size()), 0);
   assertUnit(sim.ship.isAlive());
}

void TestSimulation::construct_default()
{
   // SETUP

   // TEST
   Simulation sim(true);

   // VERIFY
   assertEquals(static_cast<int>(sim.objects.size()), 10);
   assertEquals(static_cast<int>(sim.stars.size()), 200);
   assertUnit(sim.ship.isAlive());
}

void TestSimulation::addObject()
{
   // SETUP
   Simulation sim(false);
   CollisionDouble* pObj = new CollisionDouble(Position(20000000.0, 0.0), 10.0);

   // TEST
   sim.addObject(nullptr);
   sim.addObject(pObj);

   // VERIFY
   assertEquals(static_cast<int>(sim.objects.size()), 1);
   assertUnit(sim.objects[0] == pObj);
}

void TestSimulation::collidesWithEarth_outside()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(128000.0);

   Simulation sim(false);
   // Earth radius = 6,378,000 m; object radius = 10 px = 1,280,000 m (sum = 7,658,000 m)
   CollisionDouble obj(Position(0.0, 8000000.0), 10.0);

   // TEST
   bool hit = sim.collidesWithEarth(obj);

   // VERIFY
   assertUnit(!hit);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::collidesWithEarth_inside()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(128000.0);

   Simulation sim(false);
   // Earth radius = 6,378,000 m; object radius = 10 px = 1,280,000 m (sum = 7,658,000 m)
   CollisionDouble obj(Position(0.0, 7000000.0), 10.0);

   // TEST
   bool hit = sim.collidesWithEarth(obj);

   // VERIFY
   assertUnit(hit);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_noOverlap()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Simulation sim(false);
   CollisionDouble* pFirst = new CollisionDouble(Position(20000000.0, 0.0), 10.0, 2);
   CollisionDouble* pSecond = new CollisionDouble(Position(20050000.0, 0.0), 10.0, 2);
   sim.addObject(pFirst);
   sim.addObject(pSecond);

   // TEST
   sim.handleCollisions();

   // VERIFY
   assertUnit(pFirst->isAlive());
   assertUnit(pSecond->isAlive());
   assertEquals(static_cast<int>(sim.objects.size()), 2);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_twoObjects()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Simulation sim(false);
   // Distance = 15,000 m = 15 px <= (10 + 10) px -> collides
   CollisionDouble* pFirst = new CollisionDouble(Position(20000000.0, 0.0), 10.0, 2);
   CollisionDouble* pSecond = new CollisionDouble(Position(20015000.0, 0.0), 10.0, 3);
   sim.addObject(pFirst);
   sim.addObject(pSecond);

   // TEST
   sim.handleCollisions();

   // VERIFY: both original objects dead, 5 newly spawned objects added and still alive
   assertUnit(!pFirst->isAlive());
   assertUnit(!pSecond->isAlive());
   assertEquals(static_cast<int>(sim.objects.size()), 7);
   for (size_t i = 2; i < sim.objects.size(); ++i)
      assertUnit(sim.objects[i]->isAlive());

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_objectHitsEarth()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(128000.0);

   Simulation sim(false);
   CollisionDouble* pObj = new CollisionDouble(Position(0.0, 6000000.0), 10.0, 2);
   sim.addObject(pObj);

   // TEST
   sim.handleCollisions();

   // VERIFY
   assertUnit(!pObj->isAlive());
   assertEquals(static_cast<int>(sim.objects.size()), 3);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_shipHitsObject()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Simulation sim(false);
   sim.ship = Ship(Position(25000000.0, 0.0), Velocity(0.0, 0.0));
   // Ship radius = 10 px, object radius = 10 px -> 15 px apart collides
   CollisionDouble* pObj = new CollisionDouble(Position(25015000.0, 0.0), 10.0, 2);
   sim.addObject(pObj);

   // TEST
   sim.handleCollisions();

   // VERIFY: Ship dead (+4 fragments), object dead (+2 spawned) => 1 + 4 + 2 = 7
   assertUnit(!sim.ship.isAlive());
   assertUnit(!pObj->isAlive());
   assertEquals(static_cast<int>(sim.objects.size()), 7);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_shipHitsEarth()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(128000.0);

   Simulation sim(false);
   sim.ship = Ship(Position(0.0, 6000000.0), Velocity(0.0, 0.0));

   // TEST
   sim.handleCollisions();

   // VERIFY: Ship dead and spawns 4 fragments
   assertUnit(!sim.ship.isAlive());
   assertEquals(static_cast<int>(sim.objects.size()), 4);

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_projectileHitsSatellite()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Simulation sim(false);
   // Sputnik radius = 4 px, Projectile radius = 1 px -> 3 px apart collides
   Sputnik* pSputnik = new Sputnik(Position(25000000.0, 0.0), Velocity(0.0, 3000.0));
   Projectile* pBullet = new Projectile(Position(25003000.0, 0.0), Velocity(0.0, 0.0));
   sim.addObject(pSputnik);
   sim.addObject(pBullet);

   // TEST
   sim.handleCollisions();
   sim.removeInactive();

   // VERIFY: Bullet and Sputnik removed; 4 live Sputnik fragments remain
   assertEquals(static_cast<int>(sim.objects.size()), 4);
   for (SpaceObject* pObj : sim.objects)
   {
      assertUnit(pObj->isAlive());
      assertEquals(pObj->getRadius(), 2.0);
   }

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::handleCollisions_projectileHitsPart()
{
   // SETUP
   Position zoomHelper;
   double originalZoom = zoomHelper.getZoom();
   zoomHelper.setZoom(1000.0);

   Simulation sim(false);
   GPS parent(Position(25000000.0, 0.0), Velocity(0.0, 3000.0));
   GPSCenter* pPart = new GPSCenter(parent, Angle(0.0));
   Projectile* pBullet = new Projectile(pPart->getPosition(), Velocity(0.0, 0.0));
   sim.addObject(pPart);
   sim.addObject(pBullet);

   // TEST
   sim.handleCollisions();
   sim.removeInactive();

   // VERIFY: Bullet and GPSCenter removed; 3 live fragments remain
   assertEquals(static_cast<int>(sim.objects.size()), 3);
   for (SpaceObject* pObj : sim.objects)
   {
      assertUnit(pObj->isAlive());
      assertEquals(pObj->getRadius(), 2.0);
   }

   // TEARDOWN
   zoomHelper.setZoom(originalZoom);
}

void TestSimulation::removeInactive()
{
   // SETUP
   int deletedCount = 0;
   Simulation sim(false);
   CollisionDouble* pAlive = new CollisionDouble(Position(20000000.0, 0.0), 10.0, 0, &deletedCount);
   CollisionDouble* pDead1 = new CollisionDouble(Position(30000000.0, 0.0), 10.0, 0, &deletedCount);
   CollisionDouble* pDead2 = new CollisionDouble(Position(40000000.0, 0.0), 10.0, 0, &deletedCount);
   pDead1->destroy();
   pDead2->destroy();

   sim.addObject(pAlive);
   sim.addObject(pDead1);
   sim.addObject(pDead2);

   // TEST
   sim.removeInactive();

   // VERIFY
   assertEquals(deletedCount, 2);
   assertEquals(static_cast<int>(sim.objects.size()), 1);
   assertUnit(sim.objects[0] == pAlive);
   assertUnit(pAlive->isAlive());
}