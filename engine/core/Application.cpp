#include "Application.h"
#include "Time.h"
#include <stdexcept>
#include <array>

namespace MaxEngine {

Application::Application() {
    CreatePipelineLayout();
    CreatePipeline();
}

Application::~Application() {
    vkDestroyPipelineLayout(m_Device.GetDevice(), m_PipelineLayout, nullptr);
}

void Application::Run(Scene& scene) {
    while (!m_Window.ShouldClose()) {
        m_Window.PollEvents();
        Time::Update();

        float aspect = m_Renderer.GetAspectRatio();
        m_Camera.SetPerspectiveProjection(glm::radians(50.0f), aspect, 0.1f, 1000.0f);
        m_Camera.SetViewTarget(glm::vec3{0.0f, -50.0f, -100.0f}, glm::vec3{0.0f, 0.0f, 0.0f});

        if (auto commandBuffer = m_Renderer.BeginFrame()) {
            m_Renderer.BeginSwapChainRenderPass(commandBuffer);
            
            m_Pipeline->Bind(commandBuffer);

            for (auto& kv : scene.GetEntities()) {
                auto& entity = kv.second;
                
                glm::mat4 modelMatrix = entity.transform.Mat4();
                glm::mat4 projectionView = m_Camera.GetProjection() * m_Camera.GetView();
                glm::mat4 mvp = projectionView * modelMatrix;

                vkCmdPushConstants(
                    commandBuffer,
                    m_PipelineLayout,
                    VK_SHADER_STAGE_VERTEX_BIT,
                    0,
                    sizeof(glm::mat4),
                    &mvp);
                
                if (entity.mesh) {
                    entity.mesh->Bind(commandBuffer);
                    entity.mesh->Draw(commandBuffer);
                }
            }

            m_Renderer.EndSwapChainRenderPass(commandBuffer);
            m_Renderer.EndFrame();
        }
    }

    vkDeviceWaitIdle(m_Device.GetDevice());
}

void Application::CreatePipelineLayout() {
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(glm::mat4);

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(m_Device.GetDevice(), &pipelineLayoutInfo, nullptr, &m_PipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create pipeline layout!");
    }
}

void Application::CreatePipeline() {
    PipelineConfigInfo pipelineConfig{};
    Pipeline::DefaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.renderPass = m_Renderer.GetSwapChainRenderPass();
    pipelineConfig.pipelineLayout = m_PipelineLayout;
    m_Pipeline = std::make_unique<Pipeline>(
        m_Device,
        "shaders/vert.spv",
        "shaders/frag.spv",
        pipelineConfig);
}

} // namespace MaxEngine
