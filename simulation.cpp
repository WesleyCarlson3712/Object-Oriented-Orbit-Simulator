/*************************************************************
 * 1. Name:
 *      Wesley Carlson
 * 2. Assignment Name:
 *      Lab 12: Orbit Parts and Fragments
 * 3. Assignment Description:
 *      Simulate satellites, parts, fragments, projectiles, and
 *      collisions around Earth with the Dream Chaser ship.
 *****************************************************************/

#include "simulation.h"
#include "uiInteract.h" // for INTERFACE
#include "uiDraw.h"     // for RANDOM and DRAW*
#include "position.h"   // for POINT
#include "satellite.h"
#include "gps.h"
#include "sputnik.h"
#include "hubble.h"
#include "crewDragon.h"
#include "starlink.h"
#include "projectile.h"
#include "test.h"

const double SIMULATION_SECONDS_PER_FRAME = 48.0;

/**********************************************************************
 * Simulation : CONSTRUCTOR
 * Initialize the ship, Earth, and optionally populate the initial fleet.
 **********************************************************************/
Simulation::Simulation(bool populateDefault) :
   ship(Position(-450.0 * 128000.0, 450.0 * 128000.0),
        Velocity(0.0, -2000.0),
        Angle(-3.0 * Angle::PI / 4.0)),
   earth()
{
   if (populateDefault)
      createInitialObjects();
}

/**********************************************************************
 * Simulation : DESTRUCTOR
 * Release all dynamically allocated space objects.
 **********************************************************************/
Simulation::~Simulation()
{
   for (SpaceObject* pObject : objects)
      delete pObject;
   objects.clear();
}

/**********************************************************************
 * Simulation : ADD OBJECT
 * Transfer ownership of a newly allocated space object to Simulation.
 **********************************************************************/
void Simulation::addObject(SpaceObject* pObject)
{
   if (pObject)
      objects.push_back(pObject);
}

/**********************************************************************
 * Simulation : COLLIDES WITH EARTH
 * Determine whether a space object overlaps Earth's surface.
 **********************************************************************/
bool Simulation::collidesWithEarth(const SpaceObject& object) const
{
   double objectRadiusMeters = object.getRadius() * object.getPosition().getZoom();
   double collisionDistance = earth.getRadius() + objectRadiusMeters;
   return computeDistance(object.getPosition(), earth.getPosition()) <= collisionDistance;
}

/**********************************************************************
 * Simulation : CREATE INITIAL OBJECTS
 * Instantiate all satellites and background stars per design spec.
 **********************************************************************/
void Simulation::createInitialObjects()
{
   // 50 background twinkling stars
   stars.reserve(200);
   for (int i = 0; i < 200; ++i)
      stars.emplace_back(1000.0, 1000.0);

   // Sputnik: elliptical, retrograde orbit (rotates CW: 1 rotation / 7.5 real sec)
   addObject(new Sputnik(
      Position(-36515095.13, 21082000.0),
      Velocity(2050.0, 2684.68),
      Angle(0.0),
      (2.0 * Angle::PI) / (7.5 * 30.0 * 48.0)));

   // 6 GPS Satellites in 20,180 km orbit (initially facing Earth with exact angular velocity)
   // 1. (0.0 m, 26,560,000.0 m)
   addObject(new GPS(
      Position(0.0, 26560000.0),
      Velocity(-3880.0, 0.0),
      Angle(Angle::PI / 2.0)));

   // 2. (23,001,634.72 m, 13,280,000.0 m)
   addObject(new GPS(
      Position(23001634.72, 13280000.0),
      Velocity(-1940.00, 3360.18),
      Angle(5.0 * Angle::PI / 6.0)));

   // 3. (23,001,634.72 m, -13,280,000.0 m)
   addObject(new GPS(
      Position(23001634.72, -13280000.0),
      Velocity(1940.00, 3360.18),
      Angle(-5.0 * Angle::PI / 6.0)));

   // 4. (0.0 m, -26,560,000.0 m)
   addObject(new GPS(
      Position(0.0, -26560000.0),
      Velocity(3880.0, 0.0),
      Angle(-Angle::PI / 2.0)));

   // 5. (-23,001,634.72 m, -13,280,000.0 m)
   addObject(new GPS(
      Position(-23001634.72, -13280000.0),
      Velocity(1940.00, -3360.18),
      Angle(-Angle::PI / 6.0)));

   // 6. (-23,001,634.72 m, 13,280,000.0 m)
   addObject(new GPS(
      Position(-23001634.72, 13280000.0),
      Velocity(-1940.00, -3360.18),
      Angle(Angle::PI / 6.0)));

   // Hubble Space Telescope in GEO (fixed 10 degrees CW of facing left, no spin)
   addObject(new Hubble(
      Position(0.0, -42164000.0),
      Velocity(3100.0, 0.0),
      Angle(10.0 * Angle::PI / 180.0),
      0.0));

   // SpaceX Crew Dragon in LEO (rotates CCW: 1 rotation / 22 real sec)
   addObject(new CrewDragon(
      Position(0.0, 8000000.0),
      Velocity(-7900.0, 0.0),
      Angle(0.0),
      -(2.0 * Angle::PI) / (22.0 * 30.0 * 48.0)));

   // SpaceX Starlink in VLEO (rotates CCW: 1 rotation / 27 real sec)
   addObject(new Starlink(
      Position(0.0, -13020000.0),
      Velocity(5800.0, 0.0),
      Angle(0.0),
      -(2.0 * Angle::PI) / (27.0 * 30.0 * 48.0)));
}

/**********************************************************************
 * Simulation : HANDLE INPUT
 * Read user keyboard inputs and adjust ship orientation and thrust.
 **********************************************************************/
void Simulation::handleInput(const Interface* pUI)
{
   if (!pUI || !ship.isAlive())
      return;

   // Turning controls
   if (pUI->isLeft())
      ship.turn(-0.1);
   if (pUI->isRight())
      ship.turn(0.1);

   // Main thruster activation (down or up arrow)
   ship.setThrust(pUI->isUp() || pUI->isDown());

   // Fire weapon
   if (pUI->isSpace())
      addObject(ship.fire());
}

/**********************************************************************
 * Simulation : UPDATE
 * Advance physics for all entities, resolve collisions, and clean up.
 **********************************************************************/
void Simulation::update(double time)
{
   for (Star& star : stars)
      star.update();

   if (ship.isAlive())
      ship.update(time);

   for (SpaceObject* pObject : objects)
   {
      if (pObject && pObject->isAlive())
         pObject->update(time);
   }

   earth.update(time);

   handleCollisions();
   removeInactive();
}

/**********************************************************************
 * Simulation : HANDLE COLLISIONS
 * Detect Earth and pairwise object collisions, triggering polymorphic
 * breakup/destruction and appending newly spawned debris afterward.
 **********************************************************************/
void Simulation::handleCollisions()
{
   std::vector<SpaceObject*> spawned;

   // 1. Check Earth collisions for all orbiting objects
   for (SpaceObject* pObject : objects)
   {
      if (pObject && pObject->isAlive() && collidesWithEarth(*pObject))
         pObject->onCollision(spawned);
   }

   // 2. Check Earth collision for the Ship
   if (ship.isAlive() && collidesWithEarth(ship))
      ship.onCollision(spawned);

   // 3. Check Ship collisions against all alive objects
   if (ship.isAlive())
   {
      for (SpaceObject* pObject : objects)
      {
         if (pObject && pObject->isAlive() && ship.collidesWith(*pObject))
         {
            ship.onCollision(spawned);
            pObject->onCollision(spawned);
            break;
         }
      }
   }

   // 4. Check pairwise collisions among all alive objects
   for (size_t i = 0; i < objects.size(); ++i)
   {
      SpaceObject* pFirst = objects[i];
      if (!pFirst || !pFirst->isAlive())
         continue;

      for (size_t j = i + 1; j < objects.size(); ++j)
      {
         SpaceObject* pSecond = objects[j];
         if (!pSecond || !pSecond->isAlive())
            continue;

         if (pFirst->collidesWith(*pSecond))
         {
            pFirst->onCollision(spawned);
            pSecond->onCollision(spawned);
            break;
         }
      }
   }

   // 5. Add newly spawned parts/fragments after collision resolution
   for (SpaceObject* pNewObject : spawned)
      addObject(pNewObject);
}

/**********************************************************************
 * Simulation : REMOVE INACTIVE
 * Delete and remove all inactive or expired space objects.
 **********************************************************************/
void Simulation::removeInactive()
{
   for (auto it = objects.begin(); it != objects.end(); )
   {
      if (!(*it) || !(*it)->isAlive())
      {
         delete *it;
         it = objects.erase(it);
      }
      else
      {
         ++it;
      }
   }
}

/**********************************************************************
 * Simulation : DRAW
 * Draw stars, Earth, active space objects, and the ship.
 **********************************************************************/
void Simulation::draw(ogstream& gout)
{
   for (Star& star : stars)
      star.draw(gout);

   earth.draw(gout);

   for (SpaceObject* pObject : objects)
   {
      if (pObject && pObject->isAlive())
         pObject->draw(gout);
   }

   if (ship.isAlive())
      ship.draw(gout);
}

/*************************************
 * All the interesting work happens here, when
 * I get called back from OpenGL to draw a frame.
 * When I am finished drawing, then the graphics
 * engine will wait until the proper amount of
 * time has passed and put the drawing on the screen.
 **************************************/
void callBack(const Interface* pUI, void* p)
{
   Simulation* pSimulation = (Simulation*)p;

   //
   // accept input
   //
   pSimulation->handleInput(pUI);

   //
   // perform all the game logic
   //
   pSimulation->update(SIMULATION_SECONDS_PER_FRAME);

   //
   // draw everything
   //
   Position pt;
   ogstream gout(pt);

   pSimulation->draw(gout);
}

double Position::metersFromPixels = 40.0;

/*********************************
 * Initialize the simulation and set it in motion
 *********************************/
#ifdef _WIN32_X
#include <windows.h>
int WINAPI wWinMain(
   _In_ HINSTANCE hInstance,
   _In_opt_ HINSTANCE hPrevInstance,
   _In_ PWSTR pCmdLine,
   _In_ int nCmdShow)
#else // !_WIN32
int main(int argc, char** argv)
#endif // !_WIN32
{
   testRunner();

   // Initialize OpenGL
   Position ptUpperRight;
   ptUpperRight.setZoom(128000.0 /* 128km equals 1 pixel */);
   ptUpperRight.setPixelsX(1000.0);
   ptUpperRight.setPixelsY(1000.0);
   Interface ui(0, NULL,
      "Orbit Simulator",   /* name on the window */
      ptUpperRight);

   // Initialize the demo
   Simulation simulation;

   // set everything into action
   ui.run(callBack, &simulation);

   return 0;
}
