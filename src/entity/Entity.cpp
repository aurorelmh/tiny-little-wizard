
#include "Entity.h"
#include "../graphics/Renderer.h"

std::set<Entity*> Entity::s_contenant = std::set<Entity*>();

Entity::Entity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp):
    m_position(position), m_size(size), m_nameEntity(nameEntity), m_camp(camp), m_status(alive){
        loadTexture(filename, m_nameEntity);
        s_contenant.insert(this);
}

Entity::~Entity(){}

const Vector2<float>& Entity::getPosition(){
    return m_position;
}

const Vector2<float>& Entity::getSize() {
    return m_size;
}

std::vector<Vector2<float>> * Entity::makeBox() {
	float min_x = m_position[0] - m_size[0];
	float min_y = m_position[1] - m_size[1];
	float max_x = m_position[0] + m_size[0];
	float max_y = m_position[1] + m_size[1];
	Vector2<float> v_min(min_x,min_y);
	Vector2<float> v_max(max_x,max_y);
	std::vector<Vector2<float>> res;
	res.push_back(v_min);
	res.push_back(v_max);
	return &res;
}

std::vector<Vector2<float>> * Entity::makeBoxPerception(const std::vector<Vector2<float>> & box) {
	float min_x = box[0][0] - m_perception;
	float min_y = box[1][1] - m_perception;
	float max_x = box[0][0] + m_perception;
	float max_y = box[1][1] + m_perception;
	Vector2<float> v_min(min_x,min_y);
	Vector2<float> v_max(max_x,max_y);
	std::vector<Vector2<float>> res;
	res.push_back(v_min);
	res.push_back(v_max);
	return &res;
}

template <class T>
std::vector<T*> Entity::perceive() {
		std::vector<Vector2<float>> zone = makeBoxPerception(*makeBox());
		std::vector<std::shared_ptr<Entity>> elements = Map::getInstance().getEntities();
		std::vector<Entity*> result;
		for (auto it = elements.begin(), end = elements.end(); it != end; ++it)
		{
			T * current = dynamic_cast<T*>(*it);
			if (current != nullptr)
			{
				std::vector<Vector2<float>> ent_zone = current->makeBox();
				// if (((x_min de ent dans range x de zone) OU (x_max de ent dans range x de zone)) ET ((y_min de nt dans range y de zone) OU (y_max de ent dans range y de zone)))
				if(((zone[0][0] <= ent_zone[0][0] && ent_zone[0][0] <= zone[1][0]) || (zone[0][0] <= ent_zone[1][0] && ent_zone[1][0] <= zone[1][0])) && ((zone[0][1] <= ent_zone[0][1] && ent_zone[0][1] <= zone[1][1]) || (zone[0][1] <= ent_zone[1][1] && ent_zone[1][1] <= zone[1][1]))) {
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