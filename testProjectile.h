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
