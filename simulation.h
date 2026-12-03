/***********************************************************************
 * Header File:
 *    Simulation : Coordinates the orbit simulation
 * Author:
 *    Wesley Carlson
 * Summary:
 *    Manages the Earth, ship, stars, orbiting space objects,
 *    input handling, collision detection, and lifecycle cleanup.
 ************************************************************************/

#pragma once

#include <vector>
#include "earth.h"
#include "ship.h"
#include "spaceObject.h"
#include "star.h"

class Interface;
class ogstream;
class TestSimulation;

/*************************************************************************
 * Simulation
 * Everything pertaining to the orbit simulation.
 *************************************************************************/
class Simulation
{
   friend TestSimulation;

public:
   explicit Simulation(bool populateDefault = true);
   ~Simulation();

   Simulation(const Simulation&) = delete;
   Simulation& operator=(const Simulation&) = delete;

   void handleInput(const Interface* pUI);
   void update(double time);
   void handleCollisions();
   void removeInactive();
   void draw(ogstream& gout);

   void addObject(SpaceObject* pObject);
   bool collidesWithEarth(const SpaceObject& object) const;

private:
   void createInitialObjects();

   Ship ship;
   Earth earth;
   std::vector<SpaceObject*> objects;
   std::vector<Star> stars;
};
