#pragma once

#include "ComponentManager.hpp"
#include "EntityManager.hpp"
#include "SystemManager.hpp"

namespace ecs {
    class Registry {
        public:
            Registry(): _entityManager(), _componentManager(), _systemManager() {};
            ~Registry() {};

            EntityManager &getEntityManager() {
                return _entityManager;
            };

            ComponentManager &getComponentManager() {
                return _componentManager;
            };

            SystemManager &getSystemManager() {
                return _systemManager;
            };

        private:
            EntityManager _entityManager;
            ComponentManager _componentManager;
            SystemManager _systemManager;
    };
}