#ifndef _COMPETENCE_H
#define _COMPETENCE_H

#include <string>
#include <vector>
#include <memory>

class Hero; 
class Projectile;
class Entity;
class FireBall;
class Heal;
class Shield;

class Competence {        
    protected:
        Hero* m_user;
        std::string m_description;
        int m_cout;
        int m_level = 1;
        const int m_level_max = 5;

    public:
        Competence(Hero* user, const std::string& description, int cout);

        virtual ~Competence() {}

        static std::vector<Competence*> generateRandomChoices(Hero* user);

        virtual void use(std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) = 0;

        virtual void levelUpCompetence();

        std::string getName() const;

        int getCout() { return this->m_cout; }
};

#endif