#pragma once

#include "expiringObject.h"
#include "unitTest.h"

class TestExpiringObject : public ExpiringObject, public UnitTest
{
public:
    TestExpiringObject();
    explicit TestExpiringObject(int framesRemaining);

    void draw(ogstream& out) override;
    void run();

private:
    void testConstructors();
    void testUpdate();
    void testUpdate_deadObject();
};
