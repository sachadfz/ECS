#pragma once

#include "ComponentManager.hpp"
namespace ecs {
    class ISystem {
        public:jj
            virtual ~ISystem() = default;

            virtual void update(ComponentManager &) = 0;
    };
}