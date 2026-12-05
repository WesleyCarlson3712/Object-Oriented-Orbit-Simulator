/***********************************************************************
 * Source File:
 *    ExpiringObject : Abstract base class for timed space objects
 * Author:
 *    Alex Giraldo
 * Summary:
 *    Implementation of ExpiringObject physics and lifetime expiration.
 ************************************************************************/

#include "expiringObject.h"

ExpiringObject::ExpiringObject() :
    SpaceObject(),
    framesRemaining(0)
{}

ExpiringObject::ExpiringObject(int framesRemaining) :
    SpaceObject(),
    framesRemaining(framesRemaining)
{}

void ExpiringObject::update(double time)
{
    if (!isAlive())
        return;

    Acceleration acceleration = computeGravity();
    updatePosition(acceleration, time);
    updateVelocity(acceleration, time);
    updateRotation(time);

    if (framesRemaining > 0)
        --framesRemaining;

    if (isExpired())
        destroy();
}