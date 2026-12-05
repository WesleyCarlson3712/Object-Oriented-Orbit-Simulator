/***********************************************************************
 * Header File:
 *    Projectile : Represents a projectile fired by the player ship
 * Author:
 *    Alex Giraldo
 * Summary:
 *    A fast-moving bullet launched from the Dream Chaser ship.
 ************************************************************************/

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
