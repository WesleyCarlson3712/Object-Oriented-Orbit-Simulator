/***********************************************************************
 * Source File:
 *    Test Projectile : Test the Projectile class
 * Author:
 *    Alex Giraldo
 * Summary:
 *    All the unit tests for Projectile
 ************************************************************************/

#include "testProjectile.h"
#include "projectile.h"
#include "ship.h"
#include "uiDraw.h"

#include <cmath>

void TestProjectile::run()
{
    testConstructors();
    testShooterDirections();
    testUpdateAndExpire();
    testDraw();

    report("Projectile");
}

void TestProjectile::testConstructors()
{
    // SETUP

    // TEST
    Projectile defaultProjectile;
    Projectile positionedProjectile(
        Position(0.0, 42164000.0),
        Velocity(10.0, 20.0));

    // VERIFY
    assertEquals(defaultProjectile.getRadius(), 1.0);
    assertEquals(defaultProjectile.getFramesRemaining(), 70);
    assertUnit(defaultProjectile.isAlive());

    assertEquals(positionedProjectile.getRadius(), 1.0);
    assertEquals(positionedProjectile.getFramesRemaining(), 70);
    assertEquals(positionedProjectile.getVelocity().getDX(), 10.0);
    assertEquals(positionedProjectile.getVelocity().getDY(), 20.0);
}

void TestProjectile::testShooterDirections()
{
    // SETUP
    const double pixelMeters = Position().getZoom();
    const Position start(1000.0, 42164000.0);
    const Velocity startVelocity(100.0, 200.0);

    Ship upShooter(start, startVelocity, Angle(0.0), 0.0);
    Ship rightShooter(
        start, startVelocity, Angle(Angle::PI / 2.0), 0.0);
    Ship downShooter(start, startVelocity, Angle(Angle::PI), 0.0);

    // TEST
    Projectile up(upShooter);
    Projectile right(rightShooter);
    Projectile down(downShooter);

    // VERIFY
    assertEqualsTolerance(up.getPosition().getMetersX(),
        1000.0, 0.001);
    assertEqualsTolerance(up.getPosition().getMetersY(),
        42164000.0 + 19.0 * pixelMeters, 0.001);
    assertEqualsTolerance(up.getVelocity().getDX(), 100.0, 0.001);
    assertEqualsTolerance(up.getVelocity().getDY(), 9200.0, 0.001);

    assertEqualsTolerance(right.getPosition().getMetersX(),
        1000.0 + 19.0 * pixelMeters, 0.001);
    assertEqualsTolerance(right.getPosition().getMetersY(),
        42164000.0, 0.001);
    assertEqualsTolerance(right.getVelocity().getDX(), 9100.0, 0.001);
    assertEqualsTolerance(right.getVelocity().getDY(), 200.0, 0.001);

    assertEqualsTolerance(down.getPosition().getMetersX(),
        1000.0, 0.001);
    assertEqualsTolerance(down.getPosition().getMetersY(),
        42164000.0 - 19.0 * pixelMeters, 0.001);
    assertEqualsTolerance(down.getVelocity().getDX(), 100.0, 0.001);
    assertEqualsTolerance(down.getVelocity().getDY(), -8800.0, 0.001);
}

void TestProjectile::testUpdateAndExpire()
{
    // SETUP
    Projectile projectile(
        Position(0.0, 42164000.0),
        Velocity(0.0, 0.0));

    // TEST
    for (int i = 0; i < 70; ++i)
        projectile.update(1.0);

    // VERIFY
    assertEquals(projectile.getFramesRemaining(), 0);
    assertUnit(projectile.isExpired());
    assertUnit(!projectile.isAlive());
}

void TestProjectile::testDraw()
{
    // SETUP
    Projectile projectile;
    Position drawingPosition;
    ogstreamFake fake(drawingPosition);

    // TEST
    projectile.draw(fake);

    // VERIFY
    assertUnit(fake.str().find("Projectile") != std::string::npos);

    // TEARDOWN
    fake.str("");
}