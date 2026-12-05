/***********************************************************************
 * Header File:
 *    Test Fragment : Test the Fragment class
 * Author:
 *    Alex Giraldo
 * Summary:
 *    All the unit tests for Fragment
 ************************************************************************/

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
