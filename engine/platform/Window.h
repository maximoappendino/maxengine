#pragma once

#include <string>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace MaxEngine {

class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    bool ShouldClose() const;
    void PollEvents();
    
    GLFWwindow* GetNativeWindow() const { return m_Window; }
    void WaitEvents();

    bool WasResized() const { return m_FramebufferResized; }
    void ResetResizedFlag() { m_FramebufferResized = false; }

private:
    static void FramebufferResizeCallback(GLFWwindow* window, int width, int height);

    GLFWwindow* m_Window;
    bool m_FramebufferResized = false;
};

} // namespace MaxEngine
