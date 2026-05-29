#ifndef _MOVEENTITY_H
#define _MOVEENTITY_H

#include "Entity.h"
#include "../utils/MathUtils.h"
#include "../utils/Timer.h"
#include "../config.h"
#include <iostream>

/// <summary>
/// Classe représentant une entité qui peut se déplacer
/// </summary>
class MoveEntity : virtual public Entity {

protected:
    int m_speed;
    const float pixel_scale = 500.0f;

public : 
    MoveEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int speed=1):
    Entity(position, size, filename, nameEntity, 20, camp), m_speed(speed){}
    
    virtual ~MoveEntity() {}

    void setPosition(const Vector2<float>& position) {
        m_position = position;
    }

bool canMove(Vector2<float> & v) {
        std::vector<Entity*> elements = perceive();
        if(!elements.empty()) {
            std::cout << "OK ";
            auto it = elements.begin();
            auto end = elements.end();
            while(it != end) {
                Vector2<float> dir = this->getPosition().direction((*it)->getPosition());
                if(((*it)->getPosition()[0] <= m_box[0]) && (m_box[0] <= (*it)->getBox()[2])) {
                    if(dir[0] < 0) {
                        break;
                    }
                }
                if(((*it)->getBox()[0] <= m_box[2]) && (m_box[2] <= (*it)->getPosition()[0])) {
                    if(dir[0] > 0) {
                        break;
                    }
                }
                if(((*it)->getPosition()[1] <= m_box[1]) && (m_box[1] <= (*it)->getBox()[3])) {
                    if(dir[1] < 0) {
                        break;
                    }
                }
                if(((*it)->getBox()[1] <= m_box[3]) && (m_box[3] <= (*it)->getPosition()[1])) {
                    if(dir[1] > 0) {
                        break;
                    }       
                }
            }
            if(it == end) {
                return true;
            }
        }
        
        if(JeuESIR::originalTileWidth < m_position[0] && m_position[0] < JeuESIR::screenWidth - JeuESIR::originalTileWidth && JeuESIR::originalTileHeight < m_position[1] && m_position[1] < JeuESIR::screenHeight - JeuESIR::originalTileHeight) {
            return true;
        }
        else {
            if(m_position[0] <= JeuESIR::originalTileWidth) {
                return v[0] >= 0;
            }
            if(m_position[0] >= JeuESIR::screenWidth - JeuESIR::originalTileWidth) {
                return v[0] <= 0;
            }
            if(m_position[1] <= JeuESIR::originalTileHeight) {
                return v[1] >= 0;
            }
            if(m_position[1] >= JeuESIR::screenHeight - JeuESIR::originalTileHeight) {
                return v[1] <= 0;
            }
        }
        return false;
    }

    void goLeft() {
        Vector2<float> v = Vector2<float>(-1.0f, 0.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        }
        */
    }

    void goRight() {
        Vector2<float> v = Vector2<float>(1.0f, 0.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        }
        */
    }

    void goUp() {
        Vector2<float> v = Vector2<float>(0.0f, -1.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        }
        */
    }

    void goDown() {
        Vector2<float> v = Vector2<float>(0.0f, 1.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        }
        */
    }
};
#endif //_MOVEENTITY_H
