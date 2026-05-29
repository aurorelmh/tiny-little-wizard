#include "Competence.h"
#include "FireBall.h"
#include "Heal.h"
#include "Shield.h"

Competence::Competence(Hero* user, const std::string& description, int cout) : m_user(user), m_description(description), m_cout(cout) {}

Competence::Competence(Hero* user, const std::string& description, int cout, std::string icon, std::string nameEntity) : m_user(user), m_description(description), m_cout(cout), m_icon(icon), m_nameEntity(nameEntity) {}

std::vector<Competence*> Competence::generateRandomChoices(Hero* user) {
    std::vector<Competence*> v;
    v.push_back(new FireBall(user, 10, Vector2<float>(20.0f, 20.0f), 25));
    v.push_back(new Heal(user, 15, 4.0f));
    v.push_back(new Shield(user, 20, Vector2<float>(50.0f, 50.0f), 150));
    return v;
}

void Competence::levelUpCompetence() {
    m_level = std::min(m_level+1, m_level_max);
};

std::string Competence::getName() const { return m_description; }