/***********************************************************************
 * Source File:
 *    Test ExpiringObject : Test the ExpiringObject class
 * Author:
 *    Alex Giraldo
 * Summary:
 *    All unit tests for ExpiringObject, acting as a test double.
 ************************************************************************/

#include "testExpiringObject.h"

TestExpiringObject::TestExpiringObject() :
    ExpiringObject()
{
    position.setMeters(0.0, 42164000.0);
}

TestExpiringObject::TestExpiringObject(int framesRemaining) :
    ExpiringObject(framesRemaining)
{
    position.setMeters(0.0, 42164000.0);
}

void TestExpiringObject::draw(ogstream& out)
{
    (void)out;
}

void TestExpiringObject::run()
{
    testConstructors();
    testUpdate();
    testUpdate_deadObject();

    report("ExpiringObject");
}

void TestExpiringObject::testConstructors()
{
    // SETUP

    // TEST
    TestExpiringObject defaultObject;
    TestExpiringObject timedObject(3);

    // VERIFY
    assertEquals(defaultObject.getFramesRemaining(), 0);
    assertUnit(defaultObject.isExpired());
    assertUnit(defaultObject.isAlive());

    assertEquals(timedObject.getFramesRemaining(), 3);
    assertUnit(!timedObject.isExpired());
    assertUnit(timedObject.isAlive());
}

void TestExpiringObject::testUpdate()
{
    // SETUP
    TestExpiringObject object(2);
    const double radius = 42164000.0;
    const double gravity = 3.986004418e14 / (radius * radius);

    // TEST
    object.update(1.0);

    // VERIFY
    assertEquals(object.getFramesRemaining(), 1);
    assertUnit(!object.isExpired());
    assertUnit(object.isAlive());
    assertEqualsTolerance(object.getPosition().getMetersY(),
        radius - 0.5 * gravity, 0.001);
    assertEqualsTolerance(object.getVelocity().getDY(), -gravity, 0.0001);
}

void TestExpiringObject::testUpdate_deadObject()
{
    // SETUP
    TestExpiringObject object(5);
    object.destroy();

    // TEST
    object.update(1.0);

    // VERIFY
    assertEquals(object.getFramesRemaining(), 5);
    assertEquals(object.getPosition().getMetersY(), 42164000.0);
    assertEquals(object.getVelocity().getDY(), 0.0);
    assertUnit(!object.isAlive());
}