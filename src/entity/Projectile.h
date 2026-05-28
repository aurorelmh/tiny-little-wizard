#ifndef _PROJECTILE_H
#define _PROJECTILE_H

#include "MoveEntity.h"
#include "../utils/Vector2.h"

class Projectile : public MoveEntity {

public:

    Projectile(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, const int speed=1):
    MoveEntity(position, size, filename, nameEntity, camp, speed), m_speed(speed), m_camp(camp)
    {}

    void update();

};

#endif