#pragma once

#include "ComponentManager.hpp"
#include "systems/ISystem.hpp"
#include <memory>
#include <vector>
#include <concepts>

namespace ecs {

    template<typename T>
    concept is_system = std::derived_from<T, ISystem> &&
    requires(T v, ComponentManager &manager) {
        { v.update(manager) } -> std::same_as<void>;
    };

    class SystemManager {
        public:
            SystemManager(): _systems() {};
            ~SystemManager() {};

            template<is_system T>
            void addSystem() {
                std::unique_ptr<T> system = std::make_unique<T>();

                _systems.push_back(std::move(system));
            };

            template<is_system T>
            T* getSystem() {
                for (auto &system : _systems) {
                    if (T *ptr = dynamic_cast<T*>(system.get())) {
                        return ptr;
                    }
                }
                return nullptr;
            };

            template<is_system T>
            void removeSystem() {
                for (auto it = _systems.begin(); it != _systems.end(); ++it) {
                    if (dynamic_cast<T*>(it->get())) {
                        _systems.erase(it);
                        return;
                    }
                }
            };

            void update(ComponentManager &manager) {
                for (auto &system: _systems) {
                    system->update(manager);
                }
            };
        private:
            std::vector<std::unique_ptr<ISystem>> _systems;
    };
}
