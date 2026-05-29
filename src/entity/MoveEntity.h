#ifndef _MOVEENTITY_H
#define _MOVEENTITY_H

#include "Entity.h"
#include "../utils/MathUtils.h"
#include "../utils/Timer.h"
#include <iostream> 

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

    bool canMove(Vector2<float> & v) {
        std::vector<Entity*> elements = perceive();
        if(!elements.empty()) {
            auto it = elements.begin();
            auto end = elements.end();
<<<<<<< Updated upstream
            while(it != end) {
                Vector2<float> dir = this->getPosition().direction((*it)->getPosition());
                if(dir == v || Vector2<float>(dir[0], 0) == v || Vector2<float>(0, dir[1]) == v) {
                    break;
=======
            bool cont = true;
            while(cont && it != end) {
                std::vector<float> box = (*it)->getBox();
                if((box[0] <= m_position[0] + 5 && m_position[0] + 5 <= box[2]) && ((box[1] <= m_box[1] && m_box[1] <= box[3]) || (box[1] <= m_position[1] && m_position[1] <= box[3]) || (box[1] <= m_box[3] && m_box[3] <= box[3]))) {
                    std::cout << "1" << std::endl;
                    if(v[0] < 0) {
                        cont = false;
                    }
                }
                else if((box[0] <= m_position[0]) && ((box[1] <= m_box[1] && m_box[1] <= box[3]) || (box[1] <= m_position[1] && m_position[1] <= box[3]) || (box[1] <= m_box[3] && m_box[3] <= box[3]))) {
                    std::cout << "2" << std::endl;
                    if(v[0] > 0) {
                        cont = false;
                    }
                }
                // if(((*it)->getBox()[3] < m_position[1]) && (m_box[1] < (*it)->getBox()[3])) {
                    std::cout << "3" << std::endl;
                    if(v[1] < 0) {
                        cont = false;
                    }
                }
                // else if (((*it)->getBox()[1] < m_box[3]) && (m_position[1] < (*it)->getBox()[1])) {
                    std::cout << "4" << std::endl;
                    if(v[1] > 0) {
                        cont = false;
                    }       
>>>>>>> Stashed changes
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
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
    }

    void goRight() {
        Vector2<float> v = Vector2<float>(1.0f, 0.0f);
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
    }

    void goUp() {
        Vector2<float> v = Vector2<float>(0.0f, -1.0f);
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
    }

    void goDown() {
        Vector2<float> v = Vector2<float>(0.0f, 1.0f);
        if(canMove(v)) {
            setPosition(m_position + v * (m_speed*pixel_scale) * Timer::dt());
            makeBox();
        }
    }
};

#endif //_MOVEENTITY_H