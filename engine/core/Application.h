#pragma once

#include "../platform/Window.h"
#include "../render/Device.h"
#include "../render/Renderer.h"
#include "../render/Pipeline.h"
#include "../render/Camera.h"
#include "../scene/Scene.h"
#include <memory>

namespace MaxEngine {

class Application {
public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;

    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run(Scene& scene);

    Device& GetDevice() { return m_Device; }

private:
    void LoadModels();
    void CreatePipelineLayout();
    void CreatePipeline();

    Window m_Window{WIDTH, HEIGHT, "MaxEngine"};
    Device m_Device{m_Window.GetNativeWindow()};
    Renderer m_Renderer{m_Window, m_Device};

    Camera m_Camera;

    std::unique_ptr<Pipeline> m_Pipeline;
    VkPipelineLayout m_PipelineLayout;
};

} // namespace MaxEngine
