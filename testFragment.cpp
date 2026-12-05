/***********************************************************************
 * Source File:
 *    Test Fragment : Test the Fragment class
 * Author:
 *    Alex Giraldo
 * Summary:
 *    All the unit tests for Fragment
 ************************************************************************/

#include "testFragment.h"
#include "fragment.h"
#include "ship.h"
#include "uiDraw.h"

#include <cmath>

void TestFragment::run()
{
    testConstructors();
    testRandomSpawn();
    testDeterministicDirections();
    testUpdateAndExpire();
    testDraw();

    report("Fragment");
}

void TestFragment::testConstructors()
{
    // SETUP

    // TEST
    Fragment fragment;

    // VERIFY
    assertEquals(fragment.getRadius(), 2.0);
    assertUnit(fragment.isAlive());
}

void TestFragment::testRandomSpawn()
{
    // SETUP
    Position parentPosition(1000000.0, 42164000.0);
    Velocity parentVelocity(100.0, 200.0);
    Ship parent(parentPosition, parentVelocity, Angle(0.0), 0.0);
    Angle direction(0.0);

    // TEST
    Fragment fragment(parent, direction);

    // VERIFY
    const double offset = computeDistance(parent.getPosition(), fragment.getPosition());
    const double kickDX = fragment.getVelocity().getDX() - parent.getVelocity().getDX();
    const double kickDY = fragment.getVelocity().getDY() - parent.getVelocity().getDY();
    const double kickSpeed = std::sqrt(kickDX * kickDX + kickDY * kickDY);

    assertEquals(fragment.getRadius(), 2.0);
    assertUnit(fragment.isAlive());
    assertUnit(fragment.getFramesRemaining() >= 50);
    assertUnit(fragment.getFramesRemaining() <= 100);
    assertEqualsTolerance(offset, 4.0 * parentPosition.getZoom(), 0.001);
    assertUnit(kickSpeed >= 2500.0);
    assertUnit(kickSpeed <= 4500.0);
    assertUnit(fragment.rotationRate != 0.0);
}

void TestFragment::testDeterministicDirections()
{
    // SETUP
    Position start(0.0, 42164000.0);
    Velocity startingVelocity(100.0, 200.0);
    const double kickSpeed = 6000.0;
    const double pixelMeters = start.getZoom();

    // TEST
    Fragment up(start, startingVelocity, Angle(0.0), kickSpeed, 10, 0.1);
    Fragment right(start, startingVelocity, Angle(Angle::PI / 2.0),
        kickSpeed, 10, 0.1);
    Fragment down(start, startingVelocity, Angle(Angle::PI),
        kickSpeed, 10, 0.1);

    // VERIFY
    assertEqualsTolerance(up.getPosition().getMetersX(), 0.0, 0.001);
    assertEqualsTolerance(up.getPosition().getMetersY(),
        42164000.0 + 4.0 * pixelMeters, 0.001);
    assertEqualsTolerance(up.getVelocity().getDX(), 100.0, 0.001);
    assertEqualsTolerance(up.getVelocity().getDY(), 200.0 + kickSpeed, 0.001);

    assertEqualsTolerance(right.getPosition().getMetersX(),
        4.0 * pixelMeters, 0.001);
    assertEqualsTolerance(right.getPosition().getMetersY(), 42164000.0, 0.001);
    assertEqualsTolerance(right.getVelocity().getDX(),
        100.0 + kickSpeed, 0.001);
    assertEqualsTolerance(right.getVelocity().getDY(), 200.0, 0.001);

    assertEqualsTolerance(down.getPosition().getMetersX(), 0.0, 0.001);
    assertEqualsTolerance(down.getPosition().getMetersY(),
        42164000.0 - 4.0 * pixelMeters, 0.001);
    assertEqualsTolerance(down.getVelocity().getDX(), 100.0, 0.001);
    assertEqualsTolerance(down.getVelocity().getDY(), 200.0 - kickSpeed, 0.001);
}

void TestFragment::testUpdateAndExpire()
{
    // SETUP
    Position start(0.0, 42164000.0);
    Velocity startingVelocity(0.0, 0.0);
    Fragment fragment(start, startingVelocity, Angle(0.0),
        0.0, 2, 0.1);

    // TEST
    fragment.update(1.0);
    const double angleAfterOneUpdate =
        fragment.getOrientation().getRadians();
    fragment.update(1.0);

    // VERIFY
    assertEquals(angleAfterOneUpdate, 0.1);
    assertEquals(fragment.getFramesRemaining(), 0);
    assertUnit(fragment.isExpired());
    assertUnit(!fragment.isAlive());
}

void TestFragment::testDraw()
{
    // SETUP
    Fragment fragment;
    Position drawingPosition;
    ogstreamFake fake(drawingPosition);

    // TEST
    fragment.draw(fake);

    // VERIFY
    assertUnit(fake.str().find("Fragment") != std::string::npos);

    // TEARDOWN
    fake.str("");
}