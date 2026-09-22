#pragma once

#include "ISystem.hpp"
#include "../ComponentManager.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/VelocityComponent.hpp"
#include <chrono>

namespace ecs {
    class MovementSystem : public ISystem {
        public:
            MovementSystem(): _deltaTime(500), _clock(std::chrono::steady_clock::now()) {};
            MovementSystem(int customTime): _deltaTime(customTime), _clock(std::chrono::steady_clock::now()) {};
            ~MovementSystem() {};

            void update(ComponentManager &manager) override {
                auto positions = manager.getComponents<PositionComponent>();

                std::chrono::time_point<std::chrono::steady_clock> elapsedTime = std::chrono::steady_clock::now();
                std::chrono::duration<double> time = elapsedTime - _clock;
                std::chrono::milliseconds var(_deltaTime);

                if (time < var) {
                    return;
                }

                for (auto &position: *positions) {
                    EntityId id = position.first;
                    if (manager.hasComponent<VelocityComponent>(id)) {
                        VelocityComponent *vel = manager.getComponent<VelocityComponent>(id);
                        position.second.pos_x += vel->vel_x;
                        position.second.pos_y += vel->vel_y;
                    }
                }

                _clock = std::chrono::steady_clock::now();
            };
        private:
            int _deltaTime;
            std::chrono::time_point<std::chrono::steady_clock> _clock;
    };
}
