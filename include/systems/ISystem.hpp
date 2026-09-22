#pragma once

#include "ComponentManager.hpp"
namespace ecs {
    class ISystem {
        public:
            virtual ~ISystem() = default;

            virtual void update(ComponentManager &) = 0;
    };
}