/***********************************************************************
 * Header File:
 *    Fragment : Represents a short-lived space debris fragment
 * Author:
 *    Alex Giraldo
 * Summary:
 *    A generic fragment created when satellites, parts, or the ship
 *    break apart.
 ************************************************************************/

#pragma once

#include "expiringObject.h"

class TestFragment;

class Fragment : public ExpiringObject
{
    friend TestFragment;

public:
    Fragment();
    Fragment(const SpaceObject& parent, const Angle& kickDirection);
    Fragment(const Position& position,
        const Velocity& velocity,
        const Angle& kickDirection,
        double kickSpeed,
        int lifetimeFrames,
        double spinRate);

    void draw(ogstream& out) override;
};
