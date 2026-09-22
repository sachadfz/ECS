#include "ComponentManager.hpp"
#include "Entity.hpp"
#include "components/PositionComponent.hpp"
#include "components/StatsComponent.hpp"
#include "components/VelocityComponent.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>
#include "SystemManager.hpp"
#include "ecs.hpp"
#include "systems/MoveSystem.hpp"

int main(void) {
    srand(time(NULL));
    ecs::Registry registry = ecs::Registry();
    ecs::PositionComponent pc = {10, 10};
    ecs::VelocityComponent vc = {10, 10};
    ecs::StatsComponent sc = {100, std::pair(10, 15), std::pair(10, 10), 500};

    ecs::EntityId id = registry.getEntityManager().createEntityWithComponents(registry.getComponentManager(), pc, vc, sc);
    registry.getSystemManager().addSystem<ecs::MovementSystem>();
    auto e = registry.getComponentManager().getComponent<ecs::PositionComponent>(id);
    std::cout << e->pos_x << std::endl;
    while (1) {
        registry.getSystemManager().update(registry.getComponentManager());
        if (e->pos_x > 50)
            break;
        std::cout << e->pos_x << std::endl;
    }
    registry.getComponentManager().removeComponents(id);
    registry.getComponentManager().getComponent<ecs::PositionComponent>(id);
    return 0;
}
