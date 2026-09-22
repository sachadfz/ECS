#pragma once
#include "Entity.hpp"
#include <iostream>
#include <memory>
#include <typeindex>
#include <unordered_map>

namespace ecs {

    class IComponentStorage {
        public:
            virtual ~IComponentStorage() = default;

            virtual void removeComponent(EntityId) = 0;
    };

    template<typename T>
    class ComponentStorage: public IComponentStorage {
        public:
            ComponentStorage(): components() {};
            ~ComponentStorage() {};

            void removeComponent(EntityId entity) override {
                components.erase(entity);
            };

            std::unordered_map<EntityId, T> components;
    };

    class ComponentManager {
        public:
            ComponentManager(): _componentMap() {};
            ~ComponentManager() {};

            template<typename T>
            void addComponent(EntityId entity, const T& component) {
                std::type_index type = std::type_index(typeid(T));

                if (_componentMap.find(type) == _componentMap.end()) {
                    _componentMap.emplace(type, std::make_unique<ComponentStorage<T>>());
                }

                ComponentStorage<T> *storage = static_cast<ComponentStorage<T>*>(_componentMap.at(type).get());
                storage->components.insert_or_assign(entity, component);
                std::cout << "Component has been added to entity " << entity << "." << std::endl;
            };

            template<typename T>
            void removeComponent(EntityId entity) {
                std::type_index type = std::type_index(typeid(T));

                if (_componentMap.find(type) == _componentMap.end()) {
                    std::cerr << "No components with this type have been implemented yet." << std::endl;
                    return;
                }

                ComponentStorage<T> *storage = static_cast<ComponentStorage<T>*>(_componentMap.at(type).get());
                storage->removeComponent(entity);
                std::cout << "Component has been removed from entity " << entity << "." << std::endl;
            };

            void removeComponents(EntityId entity) {
                for (auto &[type, storage]: _componentMap) {
                    storage->removeComponent(entity);
                }
            };

            template<typename T>
            T* getComponent(EntityId entity) {
                std::type_index type = std::type_index(typeid(T));

                if (_componentMap.find(type) == _componentMap.end()) {
                    std::cerr << "No components with this type have been implemented yet." << std::endl;
                    return nullptr;
                }

                ComponentStorage<T> *storage = static_cast<ComponentStorage<T>*>(_componentMap.at(type).get());
                auto component = storage->components.find(entity);

                if (component == storage->components.end()) {
                    std::cerr << "No component with this type in entity " << entity << "." << std::endl;
                    return nullptr;
                }

                return &component->second;
            };

            template<typename T>
            std::unordered_map<EntityId, T>* getComponents() {
                std::type_index type = std::type_index(typeid(T));

                if (_componentMap.find(type) == _componentMap.end()) {
                    std::cerr << "No components with this type have been implemented yet." << std::endl;
                    return nullptr;
                }

                ComponentStorage<T> *storage = static_cast<ComponentStorage<T>*>(_componentMap.at(type).get());
                return &storage->components;
            };

            template<typename T>
            bool hasComponent(EntityId entity) const {
                std::type_index type = std::type_index(typeid(T));

                if (_componentMap.find(type) == _componentMap.end()) {
                    std::cerr << "No components with this type have been implemented yet." << std::endl;
                    return false;
                }

                ComponentStorage<T> *storage = static_cast<ComponentStorage<T>*>(_componentMap.at(type).get());
                auto component = storage->components.find(entity);

                if (component == storage->components.end()) {
                    std::cerr << "No component with this type in entity " << entity << "." << std::endl;
                    return false;
                }

                return true;

            };

            std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>>& getComponentMap() {
                return _componentMap;
            };

        private:
            std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> _componentMap;
    };
}