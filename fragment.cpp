#include "fragment.h"
#include "uiDraw.h"

#include <cmath>

Fragment::Fragment() :
    ExpiringObject(75)
{
    radius = 2.0;
}

Fragment::Fragment(const SpaceObject& parent, const Angle& kickDirection) :
    ExpiringObject(random(50, 101))
{
    radius = 2.0;

    const double radians = kickDirection.getRadians();
    const double dirX = std::sin(radians);
    const double dirY = std::cos(radians);
    const double kickSpeed = random(5000.0, 9000.0);

    position = parent.getPosition();
    position.addPixelsX(4.0 * dirX);
    position.addPixelsY(4.0 * dirY);

    velocity = parent.getVelocity();
    velocity.addDX(kickSpeed * dirX);
    velocity.addDY(kickSpeed * dirY);

    rotationRate = random(-0.01, 0.01);
    if (rotationRate == 0.0)
        rotationRate = 0.005;
}

Fragment::Fragment(const Position& startingPosition,
    const Velocity& startingVelocity,
    const Angle& kickDirection,
    double kickSpeed,
    int lifetimeFrames,
    double spinRate) :
    ExpiringObject(lifetimeFrames)
{
    radius = 2.0;

    const double radians = kickDirection.getRadians();
    const double dirX = std::sin(radians);
    const double dirY = std::cos(radians);

    position = startingPosition;
    position.addPixelsX(4.0 * dirX);
    position.addPixelsY(4.0 * dirY);

    velocity = startingVelocity;
    velocity.addDX(kickSpeed * dirX);
    velocity.addDY(kickSpeed * dirY);

    rotationRate = spinRate;
}

void Fragment::draw(ogstream& out)
{
    out.drawFragment(position, orientation.getRadians());
}