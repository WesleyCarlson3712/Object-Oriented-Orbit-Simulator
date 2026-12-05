/***********************************************************************
 * Source File:
 *    Projectile : Represents a projectile fired by the player ship
 * Author:
 *    Alex Giraldo
 * Summary:
 *    Implementation of Projectile spawn physics and drawing.
 ************************************************************************/

#include "projectile.h"
#include "uiDraw.h"

#include <cmath>

Projectile::Projectile() :
    ExpiringObject(70)
{
    radius = 1.0;
}

Projectile::Projectile(const SpaceObject& shooter) :
    ExpiringObject(70)
{
    radius = 1.0;

    const double radians = shooter.getOrientation().getRadians();
    const double dirX = std::sin(radians);
    const double dirY = std::cos(radians);

    position = shooter.getPosition();
    position.addPixelsX(19.0 * dirX);
    position.addPixelsY(19.0 * dirY);

    velocity = shooter.getVelocity();
    velocity.addDX(9000.0 * dirX);
    velocity.addDY(9000.0 * dirY);
}

Projectile::Projectile(const Position& startingPosition,
    const Velocity& startingVelocity) :
    ExpiringObject(70)
{
    radius = 1.0;
    position = startingPosition;
    velocity = startingVelocity;
}

void Projectile::draw(ogstream& out)
{
    out.drawProjectile(position);
}