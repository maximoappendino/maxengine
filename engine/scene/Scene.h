#pragma once

#include "Entity.h"
#include <vector>
#include <unordered_map>

namespace MaxEngine {

class Scene {
public:
    Scene() = default;
    ~Scene() = default;

    void AddEntity(Entity entity) {
        m_Entities.emplace(entity.GetId(), entity);
    }

    std::unordered_map<Entity::id_t, Entity>& GetEntities() { return m_Entities; }

private:
    std::unordered_map<Entity::id_t, Entity> m_Entities;
};

} // namespace MaxEngine
