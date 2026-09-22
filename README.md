# The Super ECS by me

This repository contains my own Entity Component System, which I think is great and quite modular. Besides my belief in the greatness of this code, I do think that I could use references instead of pointers and throw erros instead of returning nullptr. This could be a change I have to make in a near future.

## Entities

Entites are uint64_t represented by EntityId, which means you can add a lot of entites.

You can freely add an Entity class and implement its properties, for exemple, if you are making a game, an Entity class with an alive boolean could be usefull.

Their Ids are managed by the EntityManager, which could also manage the Entity class if you wish to implement one.

## Components

Components are data structures. They contain informations to attach to entities. You can add any component. You can see exemples in include/components.

These components are managed with the ComponentManager. It contains an unordered map that has a type_index as key and a unique pointer to an IComponentStorage as value. The ComponentStorage is a template class that contains components in a map, with an EntityId as key and the component type as value. All the methods in ComponentManager are template functions, so any component should work.

## Systems

Systems are what updates components. They are managed by a SystemManager containing a vector of ISystem, which is the interface to that systems must inherit from. Even if the functions in SystemManager are templates, the type must follow the is_system concept.

You can see exemples of systems in include/systems.

---

There is also a test main function if you wish to try the code. Feel free to modify it.

The code is only in hpp files. You can change this by putting the code in cpp files. If any modifications is made in hpp files, don't forget to ```make re```, else it won't take the changes into account.