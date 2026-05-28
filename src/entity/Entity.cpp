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