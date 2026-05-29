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
            auto it = elements.begin();
            auto end = elements.end();
            bool cont = true;
            while(cont && it != end) {
                std::vector<float> box = (*it)->getBox();
                if(((*it)->getPosition()[0] <= m_position[0] && m_position[0] <= box[2]) && ((box[1] <= m_box[1] && m_box[1] <= box[3]) || (box[1] <= m_position[1] && m_position[1] <= box[3]) || (box[1] <= m_box[3] && m_box[3] <= box[3]))) {
                    if(v[0] < 0) {
                        cont = false;
                    }
                }
                else if(((m_position[0]) <= (*it)->getPosition()[0] && box[0] <= m_position[0]) && ((box[1] <= m_box[1] && m_box[1] <= box[3]) || (box[1] <= m_position[1] && m_position[1] <= box[3]) || (box[1] <= m_box[3] && m_box[3] <= box[3]))) {
                    if(v[0] > 0) {
                        cont = false;
                    }
                }
                if(((*it)->getPosition()[1] <= m_position[1] && m_position[1] <= box[3]) && ((box[0] <= m_box[0] && m_box[0] <= box[2]) || (box[0] <= m_position[0] && m_position[0] <= box[2]) || (box[0] <= m_box[2] && m_box[2] <= box[2]))) {
                    if(v[1] < 0) {
                        cont = false;
                    }
                }
                else if (((m_position[1]) <= (*it)->getPosition()[1] && box[1] <= m_position[1]) && ((box[0] <= m_box[0] && m_box[0] <= box[2]) || (box[0] <= m_position[0] && m_position[0] <= box[2]) || (box[0] <= m_box[2] && m_box[2] <= box[2]))) {
                    if(v[1] > 0) {
                        cont = false;
                    }
                }
                ++it;
            }
            if(cont && it == end) {
                return true;
            }
            if(!cont) {
                return false;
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
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
        */
    }

    void goRight() {
        Vector2<float> v = Vector2<float>(1.0f, 0.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
        */
    }

    void goUp() {
        Vector2<float> v = Vector2<float>(0.0f, -1.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
        */
    }

    void goDown() {
        Vector2<float> v = Vector2<float>(0.0f, 1.0f);
        m_position = m_position + v * (m_speed*pixel_scale) * Timer::dt();
        /*
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
        */
    }
};
#endif //_MOVEENTITY_H
