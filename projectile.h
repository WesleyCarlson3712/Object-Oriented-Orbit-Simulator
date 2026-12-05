#pragma once

#include "expiringObject.h"

class TestProjectile;

class Projectile : public ExpiringObject
{
    friend TestProjectile;

public:
    Projectile();
    explicit Projectile(const SpaceObject& shooter);
    Projectile(const Position& position,
        const Velocity& velocity);

    void draw(ogstream& out) override;
};
