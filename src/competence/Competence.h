#ifndef _COMPETENCE_H
#define _COMPETENCE_H

#include <string>
#include "Hero.h"

class Competence {

private:
    const int m_level_max = 5;
    int m_level = 1;
    
protected:
    Hero m_user;
    const std::string m_description;
    int m_cout;


public:
    Competence(Hero user, std::string description, int cout) : 
    m_description(description), m_cout(cout) {}

    virtual void use();

    void level_up() {
        m_level = std::max(m_level+1, m_level_max)
    }

};

#endif