/***********************************************************************
 * Header File:
 *    Test Projectile : Test the Projectile class
 * Author:
 *    Alex Giraldo
 * Summary:
 *    All the unit tests for Projectile
 ************************************************************************/

#pragma once

#include "unitTest.h"

class TestProjectile : public UnitTest
{
public:
    void run();

private:
    void testConstructors();
    void testShooterDirections();
    void testUpdateAndExpire();
    void testDraw();
};
