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
