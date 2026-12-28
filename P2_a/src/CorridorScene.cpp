#include "CorridorScene.h"

#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

namespace p2a {

    CorridorScene::CorridorScene(const CorridorConfig& config) {
        rebuild(config);
    }

    void CorridorScene::rebuild(const CorridorConfig& config) {
        m_config = config;
        m_sections.clear();
        m_items.clear();

        const int count = std::max(1, m_config.sectionCount);
        m_sections.reserve(static_cast<std::size_t>(count));
        
        m_items.reserve(static_cast<std::size_t>(count) * 4 + (m_config.includeCenterSphere ? 1 : 0));

        for (int i = 0; i < count; ++i) {
            const float z = -static_cast<float>(i) * m_config.sectionSpacing;
            appendSection(z);
        }

        if (m_config.includeCenterSphere) {
            DrawItem sphere;
            sphere.mesh = MeshKind::Sphere;
            sphere.material = Material{
                .baseColor = { 0.85f, 0.86f, 0.90f },
                .ambientScale = 0.15f,
                .diffuseScale = 0.9f,
                .specularStrength = 0.95f,
                .shininess = 128.0f
            };
            const float centerZ = -0.5f * static_cast<float>(count - 1) * m_config.sectionSpacing;
            const glm::mat4 sphereModel = glm::translate(glm::mat4(1.0f), { 0.0f, 1.8f, centerZ });
            setItemTransform(sphere, sphereModel);
            m_items.push_back(sphere);
        }
    }

    void CorridorScene::appendSection(float z) {
        Section sec;
        sec.z = z;
        sec.startIndex = m_items.size();

        Material stoneCol{
            .baseColor = { 0.56f, 0.57f, 0.60f },
            .ambientScale = 0.2f,
            .diffuseScale = 1.0f,
            .specularStrength = 0.35f,
            .shininess = 24.0f
        };
        Material beamMat{
            .baseColor = { 0.44f, 0.45f, 0.48f },
            .ambientScale = 0.2f,
            .diffuseScale = 0.95f,
            .specularStrength = 0.25f,
            .shininess = 16.0f
        };
        Material floorMat{
            .baseColor = { 0.62f, 0.63f, 0.66f },
            .ambientScale = 0.18f,
            .diffuseScale = 1.0f,
            .specularStrength = 0.8f, 
            .shininess = 96.0f
        };

        m_items.push_back(DrawItem{ .material = stoneCol, .mesh = MeshKind::Cube }); // left
        m_items.push_back(DrawItem{ .material = stoneCol, .mesh = MeshKind::Cube }); // right
        m_items.push_back(DrawItem{ .material = beamMat,  .mesh = MeshKind::Cube }); // up
        m_items.push_back(DrawItem{ .material = floorMat, .mesh = MeshKind::Cube }); // floor

        sec.count = 4;
        updateSectionTransforms(sec);
        m_sections.push_back(sec);
    }

    void CorridorScene::updateSectionTransforms(Section& section) {
        const float w = m_config.halfWidth;
        const float h = m_config.columnHeight;
        const float t = m_config.columnThickness;
        const float bh = m_config.beamHeight;
        const float ft = m_config.floorThickness;
        const float z = section.z;

        // left
        glm::mat4 leftM = glm::translate(glm::mat4(1.0f), { -w, h * 0.5f, z });
        leftM = glm::scale(leftM, { t, h, t });
        setItemTransform(m_items[section.startIndex + 0], leftM);

        // right
        glm::mat4 rightM = glm::translate(glm::mat4(1.0f), { w, h * 0.5f, z });
        rightM = glm::scale(rightM, { t, h, t });
        setItemTransform(m_items[section.startIndex + 1], rightM);

        // up
        glm::mat4 beamM = glm::translate(glm::mat4(1.0f), { 0.0f, h + bh * 0.5f, z });
        beamM = glm::scale(beamM, { w * 2.0f + t, bh, t });
        setItemTransform(m_items[section.startIndex + 2], beamM);

        // floor
        glm::mat4 floorM = glm::translate(glm::mat4(1.0f), { 0.0f, -ft * 0.5f, z });
        floorM = glm::scale(floorM, { w * 2.0f + t * 2.0f, ft, m_config.sectionSpacing + 0.05f });
        setItemTransform(m_items[section.startIndex + 3], floorM);
    }

    void CorridorScene::recycleBehindCamera(float cameraZ, float recycleMargin) {
        if (m_sections.empty()) {
            return;
        }

        float minZ = m_sections.front().z;
        for (const auto& s : m_sections) {
            minZ = std::min(minZ, s.z);
        }

        for (auto& s : m_sections) {
            if (s.z > cameraZ + recycleMargin) {
                minZ -= m_config.sectionSpacing;
                s.z = minZ;
                updateSectionTransforms(s);
            }
        }
        m_farthestZ = minZ;
    }

    void CorridorScene::setItemTransform(DrawItem& item, const glm::mat4& model) {
        item.model = model;
        item.normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    }

} // namespace p2a
