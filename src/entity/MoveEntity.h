#ifndef _MOVEENTITY_H
#define _MOVEENTITY_H

#include "Entity.h"
#include "../utils/MathUtils.h"
#include "../utils/Timer.h"

/// <summary>
/// Classe représentant une entité qui peut se déplacer
/// </summary>
class MoveEntity : virtual public Entity {

protected:
    int m_speed;
    const float pixel_scale = 750.0f;

public : 
    MoveEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int speed=1):
    Entity(position, size, filename, nameEntity, camp), m_speed(speed){}
    
    virtual ~MoveEntity() {}

    void setPosition(const Vector2<float>& position) {
        m_position = position;
    }

    void goLeft() {
        m_position = m_position + Vector2<float>(-1.0f, 0.0f) * (m_speed*pixel_scale) * Timer::dt();
    }

    void goRight() {
        m_position = m_position + Vector2<float>(1.0f, 0.0f) * (m_speed*pixel_scale) * Timer::dt();
    }

    void goUp() {
        m_position = m_position + Vector2<float>(0.0f, -1.0f) * (m_speed*pixel_scale) * Timer::dt();
    }

    void goDown() {
        m_position = m_position + Vector2<float>(0.0f, 1.0f) * (m_speed*pixel_scale) * Timer::dt();
    }
};

#endif //_MOVEENTITY_H