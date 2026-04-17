#pragma once

#include "../platform/Window.h"
#include "Device.h"
#include "Swapchain.h"
#include <memory>
#include <vector>
#include <cassert>

namespace MaxEngine {

class Renderer {
public:
    Renderer(Window& window, Device& device);
    ~Renderer();

    VkRenderPass GetSwapChainRenderPass() const { return m_RenderPass; }
    float GetAspectRatio() const { return m_Swapchain->GetExtent().width / (float)m_Swapchain->GetExtent().height; }
    bool IsFrameInProgress() const { return m_IsFrameStarted; }

    VkCommandBuffer GetCurrentCommandBuffer() const {
        assert(m_IsFrameStarted && "Cannot get command buffer when frame not in progress");
        return m_CommandBuffers[m_CurrentFrameIndex];
    }

    int GetFrameIndex() const {
        assert(m_IsFrameStarted && "Cannot get frame index when frame not in progress");
        return m_CurrentFrameIndex;
    }

    VkCommandBuffer BeginFrame();
    void EndFrame();
    void BeginSwapChainRenderPass(VkCommandBuffer commandBuffer);
    void EndSwapChainRenderPass(VkCommandBuffer commandBuffer);

private:
    void CreateCommandBuffers();
    void CreateSyncObjects();
    void RecreateSwapChain();
    void CreateRenderPass();

    Window& m_Window;
    Device& m_Device;
    std::unique_ptr<Swapchain> m_Swapchain;
    VkRenderPass m_RenderPass;
    VkCommandPool m_CommandPool;
    std::vector<VkCommandBuffer> m_CommandBuffers;

    std::vector<VkSemaphore> m_ImageAvailableSemaphores;
    std::vector<VkSemaphore> m_RenderFinishedSemaphores;
    std::vector<VkFence> m_InFlightFences;
    std::vector<VkFence> m_ImagesInFlight;

    uint32_t m_CurrentFrameIndex = 0;
    uint32_t m_CurrentImageIndex;
    bool m_IsFrameStarted = false;

    static const int MAX_FRAMES_IN_FLIGHT = 3;
};

} // namespace MaxEngine
