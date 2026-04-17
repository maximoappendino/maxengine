#include "Mesh.h"
#include <cstring>
#include <cassert>
#include <stdexcept>
#include <memory>

namespace MaxEngine {

Mesh::Mesh(Device& device, const Mesh::Builder& builder) : m_Device(device) {
    CreateVertexBuffers(builder.Vertices);
    CreateIndexBuffers(builder.Indices);
}

Mesh::~Mesh() {
    vkDestroyBuffer(m_Device.GetDevice(), m_VertexBuffer, nullptr);
    vkFreeMemory(m_Device.GetDevice(), m_VertexBufferMemory, nullptr);

    if (m_HasIndexBuffer) {
        vkDestroyBuffer(m_Device.GetDevice(), m_IndexBuffer, nullptr);
        vkFreeMemory(m_Device.GetDevice(), m_IndexBufferMemory, nullptr);
    }
}

void Mesh::Bind(VkCommandBuffer commandBuffer) {
    VkBuffer buffers[] = {m_VertexBuffer};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);

    if (m_HasIndexBuffer) {
        vkCmdBindIndexBuffer(commandBuffer, m_IndexBuffer, 0, VK_INDEX_TYPE_UINT32);
    }
}

void Mesh::Draw(VkCommandBuffer commandBuffer) {
    if (m_HasIndexBuffer) {
        vkCmdDrawIndexed(commandBuffer, m_IndexCount, 1, 0, 0, 0);
    } else {
        vkCmdDraw(commandBuffer, m_VertexCount, 1, 0, 0);
    }
}

void Mesh::CreateVertexBuffers(const std::vector<Vertex>& vertices) {
    m_VertexCount = static_cast<uint32_t>(vertices.size());
    assert(m_VertexCount >= 3 && "Vertex count must be at least 3");
    VkDeviceSize bufferSize = sizeof(vertices[0]) * m_VertexCount;

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;

    auto CreateBuffer = [&](VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory) {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usage;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(m_Device.GetDevice(), &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create buffer!");
        }

        VkMemoryRequirements memRequirements;
        vkGetBufferMemoryRequirements(m_Device.GetDevice(), buffer, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = m_Device.FindMemoryType(memRequirements.memoryTypeBits, properties);

        if (vkAllocateMemory(m_Device.GetDevice(), &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
            throw std::runtime_error("Failed to allocate buffer memory!");
        }

        vkBindBufferMemory(m_Device.GetDevice(), buffer, bufferMemory, 0);
    };

    CreateBuffer(
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        stagingBuffer,
        stagingBufferMemory);

    void* data;
    vkMapMemory(m_Device.GetDevice(), stagingBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, vertices.data(), (size_t)bufferSize);
    vkUnmapMemory(m_Device.GetDevice(), stagingBufferMemory);

    CreateBuffer(
        bufferSize,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        m_VertexBuffer,
        m_VertexBufferMemory);

    VkCommandBuffer commandBuffer = m_Device.BeginSingleTimeCommands();
    VkBufferCopy copyRegion{};
    copyRegion.size = bufferSize;
    vkCmdCopyBuffer(commandBuffer, stagingBuffer, m_VertexBuffer, 1, &copyRegion);
    m_Device.EndSingleTimeCommands(commandBuffer);

    vkDestroyBuffer(m_Device.GetDevice(), stagingBuffer, nullptr);
    vkFreeMemory(m_Device.GetDevice(), stagingBufferMemory, nullptr);
}

void Mesh::CreateIndexBuffers(const std::vector<uint32_t>& indices) {
    m_IndexCount = static_cast<uint32_t>(indices.size());
    m_HasIndexBuffer = m_IndexCount > 0;

    if (!m_HasIndexBuffer) return;

    VkDeviceSize bufferSize = sizeof(indices[0]) * m_IndexCount;

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;

    auto CreateBuffer = [&](VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory) {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usage;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(m_Device.GetDevice(), &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create buffer!");
        }

        VkMemoryRequirements memRequirements;
        vkGetBufferMemoryRequirements(m_Device.GetDevice(), buffer, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = m_Device.FindMemoryType(memRequirements.memoryTypeBits, properties);

        if (vkAllocateMemory(m_Device.GetDevice(), &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
            throw std::runtime_error("Failed to allocate buffer memory!");
        }

        vkBindBufferMemory(m_Device.GetDevice(), buffer, bufferMemory, 0);
    };

    CreateBuffer(
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        stagingBuffer,
        stagingBufferMemory);

    void* data;
    vkMapMemory(m_Device.GetDevice(), stagingBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, indices.data(), (size_t)bufferSize);
    vkUnmapMemory(m_Device.GetDevice(), stagingBufferMemory);

    CreateBuffer(
        bufferSize,
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        m_IndexBuffer,
        m_IndexBufferMemory);

    VkCommandBuffer commandBuffer = m_Device.BeginSingleTimeCommands();
    VkBufferCopy copyRegion{};
    copyRegion.size = bufferSize;
    vkCmdCopyBuffer(commandBuffer, stagingBuffer, m_IndexBuffer, 1, &copyRegion);
    m_Device.EndSingleTimeCommands(commandBuffer);

    vkDestroyBuffer(m_Device.GetDevice(), stagingBuffer, nullptr);
    vkFreeMemory(m_Device.GetDevice(), stagingBufferMemory, nullptr);
}

std::vector<VkVertexInputBindingDescription> Mesh::Vertex::GetBindingDescriptions() {
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(Vertex);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> Mesh::Vertex::GetAttributeDescriptions() {
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(Vertex, Position);

    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[1].offset = offsetof(Vertex, Color);
    return attributeDescriptions;
}

std::shared_ptr<Mesh> Mesh::CreateCube(Device& device, glm::vec3 color) {
    Builder builder;
    builder.Vertices = {
        // Left face
        {{-0.5f, -0.5f, -0.5f}, color},
        {{-0.5f,  0.5f,  0.5f}, color},
        {{-0.5f,  0.5f, -0.5f}, color},
        {{-0.5f, -0.5f,  0.5f}, color},

        // Right face
        {{0.5f, -0.5f, -0.5f}, color},
        {{0.5f,  0.5f,  0.5f}, color},
        {{0.5f,  0.5f, -0.5f}, color},
        {{0.5f, -0.5f,  0.5f}, color},

        // Top face
        {{-0.5f, -0.5f, -0.5f}, color},
        {{ 0.5f, -0.5f,  0.5f}, color},
        {{ 0.5f, -0.5f, -0.5f}, color},
        {{-0.5f, -0.5f,  0.5f}, color},

        // Bottom face
        {{-0.5f, 0.5f, -0.5f}, color},
        {{ 0.5f, 0.5f,  0.5f}, color},
        {{ 0.5f, 0.5f, -0.5f}, color},
        {{-0.5f, 0.5f,  0.5f}, color},

        // Nose face
        {{-0.5f, -0.5f, 0.5f}, color},
        {{ 0.5f,  0.5f, 0.5f}, color},
        {{ 0.5f, -0.5f, 0.5f}, color},
        {{-0.5f,  0.5f, 0.5f}, color},

        // Tail face
        {{-0.5f, -0.5f, -0.5f}, color},
        {{ 0.5f,  0.5f, -0.5f}, color},
        {{ 0.5f, -0.5f, -0.5f}, color},
        {{-0.5f,  0.5f, -0.5f}, color},
    };

    builder.Indices = {
        0,  1,  2,  0,  3,  1,  4,  6,  5,  4,  5,  7,  8,  10, 9,  8,  9,  11,
        12, 13, 14, 12, 15, 13, 16, 18, 17, 16, 17, 19, 20, 21, 22, 20, 23, 21
    };

    return std::make_shared<Mesh>(device, builder);
}

} // namespace MaxEngine
