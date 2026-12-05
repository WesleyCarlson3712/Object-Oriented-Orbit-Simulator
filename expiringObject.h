/***********************************************************************
 * Header File:
 *    ExpiringObject : Abstract base class for timed space objects
 * Author:
 *    Alex Giraldo
 * Summary:
 *    Base class for orbiting objects that expire after a fixed number
 *    of frames (Fragments and Projectiles).
 ************************************************************************/

#pragma once

#include "spaceObject.h"

class ExpiringObject : public SpaceObject
{
public:
    ExpiringObject();
    explicit ExpiringObject(int framesRemaining);

    bool isExpired() const { return framesRemaining <= 0; }
    int getFramesRemaining() const { return framesRemaining; }

    void update(double time) override;
    void draw(ogstream& out) override = 0;

protected:
    int framesRemaining;
};