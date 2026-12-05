#pragma once

#include "unitTest.h"

class TestFragment : public UnitTest
{
public:
    void run();

private:
    void testConstructors();
    void testRandomSpawn();
    void testDeterministicDirections();
    void testUpdateAndExpire();
    void testDraw();
};
