/***********************************************************************
 * Source File:
 *    Test Star : Test the Star class
 * Author:
 *    Wesley Carlson
 * Summary:
 *    All the unit tests for Star
 ************************************************************************/

#include "testStar.h"
#include "uiDraw.h"

void TestStar::run()
{
   construct_default();
   construct_nonDefault();
   update_phase();
   update_phaseWrap();
   reset();
   draw();

   report("Star");
}

void TestStar::construct_default()
{
   // SETUP

   // TEST
   Star star;

   // VERIFY
   assertEquals(star.position.getMetersX(), 0.0);
   assertEquals(star.position.getMetersY(), 0.0);
   assertEquals(star.phase, 0);
}

void TestStar::construct_nonDefault()
{
   // SETUP
   double width = 1000.0;
   double height = 1000.0;

   // TEST
   Star star(width, height);

   // VERIFY
   assertUnit(star.position.getPixelsX() >= -500.0 && star.position.getPixelsX() <= 500.0);
   assertUnit(star.position.getPixelsY() >= -500.0 && star.position.getPixelsY() <= 500.0);
}

void TestStar::update_phase()
{
   // SETUP
   Star star;
   star.phase = 50;

   // TEST
   star.update();

   // VERIFY
   assertEquals(star.phase, 51);
}

void TestStar::update_phaseWrap()
{
   // SETUP
   Star star;
   star.phase = 255;

   // TEST
   star.update();

   // VERIFY
   assertEquals(star.phase, 0);
}

void TestStar::reset()
{
   // SETUP
   Star star;

   // TEST
   star.reset(800.0, 600.0);

   // VERIFY
   assertUnit(star.position.getPixelsX() >= -400.0 && star.position.getPixelsX() <= 400.0);
   assertUnit(star.position.getPixelsY() >= -300.0 && star.position.getPixelsY() <= 300.0);
}

void TestStar::draw()
{
   // SETUP
   Star star;
   Position pt;
   ogstreamFake fake(pt);

   // TEST
   star.draw(fake);

   // VERIFY
   assertUnit(fake.str().find("Star") != std::string::npos);

   // TEARDOWN
   fake.str("");
}