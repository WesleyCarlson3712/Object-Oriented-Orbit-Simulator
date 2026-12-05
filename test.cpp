/***********************************************************************
 * Source File:
 *    Test : Test runner
 * Author:
 *    Br. Helfrich
 * Summary:
 *    The test runner for all the unit tests
 ************************************************************************/

#include "test.h"
#include "testPosition.h"
#include "testVelocity.h"
#include "testAngle.h"
#include "testAcceleration.h"
#include "testSpaceObject.h"
#include "testSatellite.h"
#include "testEarth.h"
#include "testThrust.h"
#include "testShip.h"
#include "testStar.h"
#include "testSimulation.h"
#include "testSatellitePart.h"
#include "testExpiringObject.h"
#include "testFragment.h"
#include "testProjectile.h"

#ifdef _WIN32
#include <windows.h>
#include <iostream>
using namespace std;
#endif

/*****************************************************************
 * TEST RUNNER
 * Runs all the unit tests
 ****************************************************************/
void testRunner()
{
#ifdef _WIN32
   AllocConsole();
   FILE* stream;
   errno_t err;
   err = freopen_s(&stream, "CONOUT$", "a", stdout);
#endif // _WIN32

   TestPosition().run();
   TestVelocity().run();
   TestAngle().run();
   TestAcceleration().run();
   TestSpaceObject().run();
   TestSatellite().run();
   TestEarth().run();
   TestThrust().run();
   TestShip().run();
   TestStar().run();
   TestSimulation().run();
   TestSatellitePart().run();
   TestExpiringObject().run();
   TestFragment().run();
   TestProjectile().run();

   std::cout << std::flush;
}
