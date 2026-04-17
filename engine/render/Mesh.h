#pragma once

#include "../render/Device.h"
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <memory>
#include <vector>

namespace MaxEngine {

class Mesh {
public:
    struct Vertex {
        glm::vec3 Position;
        glm::vec3 Color;

        static std::vector<VkVertexInputBindingDescription> GetBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> GetAttributeDescriptions();
    };

    struct Builder {
        std::vector<Vertex> Vertices;
        std::vector<uint32_t> Indices;
    };

    Mesh(Device& device, const Mesh::Builder& builder);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void Bind(VkCommandBuffer commandBuffer);
    void Draw(VkCommandBuffer commandBuffer);

    static std::shared_ptr<Mesh> CreateCube(Device& device, glm::vec3 color);

private:
    void CreateVertexBuffers(const std::vector<Vertex>& vertices);
    void CreateIndexBuffers(const std::vector<uint32_t>& indices);

    Device& m_Device;

    VkBuffer m_VertexBuffer;
    VkDeviceMemory m_VertexBufferMemory;
    uint32_t m_VertexCount;

    bool m_HasIndexBuffer = false;
    VkBuffer m_IndexBuffer;
    VkDeviceMemory m_IndexBufferMemory;
    uint32_t m_IndexCount;
};

} // namespace MaxEngine
