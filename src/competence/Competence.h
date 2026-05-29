#ifndef _COMPETENCE_H
#define _COMPETENCE_H

#include <string>

class Hero; 

class Competence {        
    protected:
        Hero* m_user;
        std::string m_description;
        int m_cout;
        int m_level = 1;
        const int m_level_max = 5;
        std::string m_icon;
        std::string m_nameEntity; 

    public:
        Competence(Hero* user, const std::string& description, int cout) : 
        m_user(user), m_description(description), m_cout(cout) {}

        virtual ~Competence() {}

        virtual void use() = 0;

        void levelUpCompetence() {
            m_level = std::min(m_level+1, m_level_max);
        };

        std::string getName() const { return m_description; }

        std::string getFilename() { return m_icon; }
        std::string getNameEntity() { return m_nameEntity; }
};

#endif