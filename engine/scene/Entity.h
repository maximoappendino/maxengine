#pragma once

#include "../math/Transform.h"
#include "../render/Mesh.h"
#include <memory>
#include <string>

namespace MaxEngine {

class Entity {
public:
    using id_t = unsigned int;

    static Entity CreateEntity() {
        static id_t currentId = 0;
        return Entity{currentId++};
    }

    id_t GetId() const { return m_Id; }

    Transform transform;
    std::shared_ptr<Mesh> mesh;
    std::string name;

private:
    Entity(id_t id) : m_Id(id) {}
    id_t m_Id;
};

} // namespace MaxEngine
