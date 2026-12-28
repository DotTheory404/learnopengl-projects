#pragma once

#include "Material.h"
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <vector>

namespace p2a {

    enum class MeshKind {
        Cube,
        Sphere
    };

    struct DrawItem {
        glm::mat4 model{ 1.0f };
        glm::mat3 normalMatrix{ 1.0f };
        Material material{};
        MeshKind mesh = MeshKind::Cube;
    };

    struct CorridorConfig {
        int sectionCount = 14;
        float sectionSpacing = 4.5f;
        float halfWidth = 3.6f;
        float columnHeight = 6.5f;
        float columnThickness = 0.75f;
        float beamHeight = 0.9f;
        float floorThickness = 0.5f;
        bool includeCenterSphere = false;
    };

    class CorridorScene {
    public:
        explicit CorridorScene(const CorridorConfig& config = {});

        void rebuild(const CorridorConfig& config);
        void recycleBehindCamera(float cameraZ, float recycleMargin = 6.0f);

        const std::vector<DrawItem>& items() const { return m_items; }
        const CorridorConfig& config() const { return m_config; }
        float farthestZ() const { return m_farthestZ; }

    private:
        struct Section {
            float z = 0.0f;
            std::size_t startIndex = 0;
            std::size_t count = 0;
        };

        void appendSection(float z);
        void updateSectionTransforms(Section& section);
        void setItemTransform(p2a::DrawItem& item, const glm::mat4& model);

        CorridorConfig m_config{};
        std::vector<Section> m_sections;
        std::vector<DrawItem> m_items;
        float m_farthestZ = 0.0f;
    };

} // namespace p2a
