#pragma once

#include "Device.h"
#include <vector>

namespace MaxEngine {

class Swapchain {
public:
    Swapchain(Device& device, VkExtent2D windowExtent, VkSwapchainKHR oldSwapchain = VK_NULL_HANDLE);
    ~Swapchain();

    VkSwapchainKHR GetSwapchain() const { return m_Swapchain; }
    VkFormat GetImageFormat() const { return m_ImageFormat; }
    VkExtent2D GetExtent() const { return m_Extent; }
    size_t GetImageCount() const { return m_Images.size(); }
    VkImageView GetImageView(size_t index) const { return m_ImageViews[index]; }
    VkFramebuffer GetFramebuffer(size_t index) const { return m_Framebuffers[index]; }

    void CreateFramebuffers(VkRenderPass renderPass);

private:
    void CreateSwapchain(VkExtent2D windowExtent, VkSwapchainKHR oldSwapchain);
    void CreateImageViews();

    VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, VkExtent2D windowExtent);

    Device& m_Device;
    VkSwapchainKHR m_Swapchain;
    std::vector<VkImage> m_Images;
    VkFormat m_ImageFormat;
    VkExtent2D m_Extent;
    std::vector<VkImageView> m_ImageViews;
    std::vector<VkFramebuffer> m_Framebuffers;
};

} // namespace MaxEngine
