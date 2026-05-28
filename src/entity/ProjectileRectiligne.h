#ifndef _PROJECTILERECTILIGNE_H
#define _PROJECTILERECTILIGNE_H

#include "Projectile.h"

class ProjectileRectiligne : public Projectile {
    void update() { 
        if (m_camp==Enemy) ? setPosition(getPosition()+Vector2<float>(0, m_speed)) : setPosition(getPosition()+Vector2<float>(0, m_speed));
    }
};

#endif