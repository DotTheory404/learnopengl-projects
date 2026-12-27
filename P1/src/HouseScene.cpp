#include "HouseScene.h"

#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
#include <vector>

namespace p1 {

    namespace {

        enum class BlockKind {
            Base,
            Wall,
            Trim,
            Door,
            Window,
            Roof,
            Chimney,
            Smoke
        };

        struct PlacedBlock {
            int x = 0;
            int y = 0;
            int z = 0;
            BlockKind kind = BlockKind::Wall;
        };

        glm::vec4 tintForKind(BlockKind kind, int x, int y, int z) {
            const float micro = 0.03f * static_cast<float>((x + y + z) % 3);
            switch (kind) {
            case BlockKind::Base:    return { 0.36f + micro, 0.24f + micro * 0.5f, 0.18f, 1.0f };
            case BlockKind::Wall:    return { 0.68f + micro, 0.60f + micro, 0.62f, 1.0f };
            case BlockKind::Trim:    return { 0.64f + micro, 0.82f + micro, 0.88f, 1.0f };
            case BlockKind::Door:    return { 0.45f, 0.26f, 0.15f, 1.0f };
            case BlockKind::Window:  return { 0.22f, 0.46f, 0.62f, 0.45f }; 
            case BlockKind::Roof:    return { 0.22f + micro, 0.12f + micro, 0.32f, 1.0f };
            case BlockKind::Chimney: return { 0.66f + micro, 0.24f, 0.20f, 1.0f };
            case BlockKind::Smoke:   return { 0.82f, 0.84f, 0.88f, 0.65f }; 
            }
            return { 1.0f, 1.0f, 1.0f, 1.0f };
        }


        bool isWindowOpening(int y, int z, int depth) {
            const bool validY = (y == 2 || y == 3);
            const int win1Center = depth / 3;
            const int win2Center = (2 * depth) / 3;
            const bool nearWin1 = std::abs(z - win1Center) <= 1;
            const bool nearWin2 = std::abs(z - win2Center) <= 1;
            return validY && (nearWin1 || nearWin2);
        }

        bool isWindowFrame(int y, int z, int depth) {
            const bool validY = (y >= 1 && y <= 4);
            const int win1Center = depth / 3;
            const int win2Center = (2 * depth) / 3;
            const bool nearWin1 = std::abs(z - win1Center) <= 2;
            const bool nearWin2 = std::abs(z - win2Center) <= 2;
            return validY && (nearWin1 || nearWin2) && !isWindowOpening(y, z, depth);
        }

    } // namespace

    std::vector<HouseBlockInstance> buildHouseInstances(
        const HouseLayoutConfig& config,
        float elapsedSeconds
    ) {
        const int width = std::max(9, config.gridSize | 1); 
        const int depth = width + 2;
        const int wallHeight = 5;
        const int halfRoofSteps = width / 2;

        std::vector<PlacedBlock> blocks;

        const int doorCenterX = width / 2;
        for (int y = 0; y < wallHeight; ++y) {
            for (int z = 0; z < depth; ++z) {
                for (int x = 0; x < width; ++x) {
                    const bool isBorderX = (x == 0 || x == width - 1);
                    const bool isBorderZ = (z == 0 || z == depth - 1);
                    if (!isBorderX && !isBorderZ) {
                        continue; 
                    }

                    if (y == 0) {
                        blocks.push_back({ x, y, z, BlockKind::Base });
                        continue;
                    }

               
                    if (z == depth - 1 && std::abs(x - doorCenterX) <= 1 && y <= 3) {
                        if (std::abs(x - doorCenterX) == 1 || y == 3) {
                            blocks.push_back({ x, y, z, BlockKind::Trim });
                        }
                        else {
                            blocks.push_back({ x, y, z, BlockKind::Door });
                        }
                        continue;
                    }

                 
                    if (isBorderX && y >= 1 && y <= 4) {
                        if (isWindowOpening(y, z, depth)) {
                            blocks.push_back({ x, y, z, BlockKind::Window });
                            continue;
                        }
                        if (isWindowFrame(y, z, depth)) {
                            blocks.push_back({ x, y, z, BlockKind::Trim });
                            continue;
                        }
                    }

                    blocks.push_back({ x, y, z, BlockKind::Wall });
                }
            }
        }

        for (int step = 0; step <= halfRoofSteps; ++step) {
            const int y = wallHeight + step;
            const int minX = step;
            const int maxX = width - 1 - step;
            if (minX > maxX) {
                break;
            }

            for (int z = 0; z < depth; ++z) {
                for (int x = minX; x <= maxX; ++x) {
                    const bool isSlopeEdge = (x == minX || x == maxX);
                    const bool isGableEnd = (z == 0 || z == depth - 1);
                    if (isSlopeEdge || isGableEnd) {
                        blocks.push_back({ x, y, z, BlockKind::Roof });
                    }
                }
            }
        }

        const int chimneyX = width - 3;
        const int chimneyZ = depth / 2;
        const int chimneyTopY = wallHeight + halfRoofSteps + 1;
        for (int y = wallHeight; y <= chimneyTopY; ++y) {
            blocks.push_back({ chimneyX, y, chimneyZ, BlockKind::Chimney });
        }

        for (int i = 0; i < 4; ++i) {
            blocks.push_back({ chimneyX, chimneyTopY + 1 + i, chimneyZ, BlockKind::Smoke }); 
        }

        std::vector<HouseBlockInstance> instances;
        instances.reserve(blocks.size());

        const float stepSize = config.cubeSize + config.gap;
        const float centerX = 0.5f * static_cast<float>(width - 1);
        const float centerZ = 0.5f * static_cast<float>(depth - 1);

        for (const auto& b : blocks) {
            glm::vec3 pos{
                (static_cast<float>(b.x) - centerX) * stepSize,
                static_cast<float>(b.y) * stepSize,
                (static_cast<float>(b.z) - centerZ) * stepSize
            };

            if (b.kind == BlockKind::Smoke) {
                const float t = elapsedSeconds * 1.4f + static_cast<float>(b.y) * 0.7f;
                pos.x += std::sin(t) * 0.25f + static_cast<float>(b.y - chimneyTopY) * 0.18f;
                pos.z += std::cos(t) * 0.15f;
            }

            //glm::mat4 model(1.0f);
            //model = glm::translate(model, pos);

            const float phase = static_cast<float>(b.x + b.y + b.z) * 0.4f;
            const float waveOffsetY = std::sin(elapsedSeconds * 1.5f + phase) * (config.spinAmplitude * 4.0f);
            const float spinAngle = elapsedSeconds * 0.6f + static_cast<float>(b.x) * 0.2f;


            glm::mat4 model(1.0f);
            model = glm::translate(model, pos + glm::vec3{ 0.0f, waveOffsetY, 0.0f });
            model = glm::rotate(model, spinAngle, { 0.0f, 1.0f, 0.0f });



            instances.push_back(HouseBlockInstance{
                .model = model,
                .tint = tintForKind(b.kind, b.x, b.y, b.z)
                });
        }

        return instances;
    }

} // namespace p1
