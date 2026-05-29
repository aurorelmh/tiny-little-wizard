
#include "Entity.h"
#include "../graphics/Renderer.h"
#include <iostream> 

std::set<Entity*> Entity::s_contenant = std::set<Entity*>();

Entity::Entity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, float m_perception, Camps camp):
    m_position(position), m_size(size), m_nameEntity(nameEntity), m_perception(m_perception), m_camp(camp), m_status(alive){
        loadTexture(filename, m_nameEntity);
        s_contenant.insert(this);
		makeBox();
		makeBox(true);
}

Entity::~Entity(){}

const Vector2<float> & Entity::getPosition(){
    return m_position;
}

const Vector2<float> & Entity::getSize() {
    return m_size;
}

<<<<<<< Updated upstream
void Entity::makeBox(std::vector<float> * res, bool perception) {
=======
const std::vector<float> Entity::getBox() {
	makeBox();
	return m_box;
}

void Entity::makeBox(bool perception) {
>>>>>>> Stashed changes
	if(perception) {
		Vector2<float> v_perception(m_perception,m_perception);
		Vector2<float> v_min(m_position - (m_size + v_perception));
		Vector2<float> v_max(m_position + (m_size + v_perception));
		m_box_perception.clear();
		m_box_perception.push_back(v_min[0]);
		m_box_perception.push_back(v_min[1]);
		m_box_perception.push_back(v_max[0]);
		m_box_perception.push_back(v_max[1]);
	}
	else {
		Vector2<float> v_min(m_position - m_size);
		Vector2<float> v_max(m_position + m_size);
		m_box.clear();
		m_box.push_back(v_min[0]);
		m_box.push_back(v_min[1]);
		m_box.push_back(v_max[0]);
		m_box.push_back(v_max[1]);
	}
}

std::vector<Entity*> Entity::perceive() {
	std::vector<Entity*> result;
	for (auto it = s_contenant.begin() ; it != s_contenant.end() ; ++it) {
		Entity * current = dynamic_cast<Entity*>(*it);
		if (current != this && current != nullptr) {
			// if (((x_min de ent dans range x de zone) OU (x_max de ent dans range x de zone)) ET ((y_min de nt dans range y de zone) OU (y_max de ent dans range y de zone)))
			if(((m_box[0] <= m_box_perception[0] && m_box_perception[0] <= m_box[2]) || (m_box[0] <= m_box_perception[2] && m_box_perception[2] <= m_box[2])) && ((m_box[1] <= m_box_perception[1] && m_box_perception[1] <= m_box[3]) || (m_box[1] <= m_box_perception[3] && m_box_perception[3] <= m_box[3]))) {
				result.push_back(current);
			}
		}
	}
	return result;
}

void Entity::loadTexture(const std::string &filename, const std::string &nameEntity) {
    m_nameEntity = nameEntity;
    m_texture = TextureManager::getInstance()->loadTexture(filename, m_nameEntity);
}

void Entity::render() {
    Renderer::getInstance()->drawTexture(m_texture.get(), m_position, Vector2<float>(m_texture->getWidth(), m_texture->getHeight()), 0.f);
}

void Entity::isDead(){
    m_status=dead;
}