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
        std::string m_icon;
        std::string m_nameEntity; 

    public:
        Competence(Hero* user, const std::string& description, int cout);

        virtual ~Competence() {}

        static std::vector<Competence*> generateRandomChoices(Hero* user);

        virtual void use(std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) = 0;

<<<<<<< HEAD
        std::string getName() const { return m_description; }

        std::string getFilename() { return m_icon; }
        std::string getNameEntity() { return m_nameEntity; }
=======
        virtual void levelUpCompetence();

        std::string getName() const;

        int getCout() { return this->m_cout; }
>>>>>>> 8441ee3b21a5a0200e2c9579bc63e547036164ca
};

#endif