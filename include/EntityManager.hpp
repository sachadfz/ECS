#pragma once

#include "ComponentManager.hpp"
#include "Entity.hpp"

namespace ecs {

    class EntityManager {
        public:
            EntityManager(): _incrementalId(1), _nextId(0) {};
            ~EntityManager() {};

            int createEntity() {
                if (_nextId == 0) {
                    return _incrementalId++;
                }
                EntityId tempId = _nextId;
                _nextId = 0;
                return tempId;
            };

            template<typename... Ts>
            int createEntityWithComponents(ComponentManager &manager, Ts&&... components) {
                EntityId id = createEntity();
                (manager.addComponent(id, components), ...);
                return id;
            }

            void destroyEntity(EntityId entity, ComponentManager &manager) {
                _nextId = entity;
                manager.removeComponents(entity);
            };

        private:
            EntityId _incrementalId;
            EntityId _nextId;
    };
}
