# Components

## What is a Component?
A Component is a data structure that holds specific properties or attributes of an entity. In an Entity-Component-System (ECS) architecture, components are used to define the characteristics and behaviors of entities. Each component typically represents a single aspect of an entity, such as its position, velocity, health, or appearance. Components are designed to be modular and reusable, allowing developers to easily add or remove functionality from entities by attaching or detaching components.

### Component in the Aurea-Engine
In the Aurea-Engine, a Component is represented by a struct that inherits from the `IComponent` interface. This interface is mainly used to reduce code duplication and generation at compile time (this project uses a lot of templates).

### Example of a Component
```cpp
#include "IComponent.hpp"

struct PositionComponent : public IComponent { // Inherit from IComponent, this way, it follows the Concept of a Component
    public:
        PositionComponent(float x, float y) : x(x), y(y) {} // Constructor to initialize the component's data

    float x; // X coordinate
    float y; // Y coordinate
};
```

### Using Components
To use a component in the Aurea-Engine, you typically initialize a ComponentArray for the specific component type and then add, remove, or access components associated with entities.

```cpp
#include "ComponentArray.hpp"

ComponentArray<PositionComponent> positionComponents; // Create a ComponentArray for PositionComponent
EntityID entity = 1; // Example entity ID
positionComponents.emplace(entity, 4.0f, 5.0f); // Add a PositionComponent to the entity (x=4.0, y=5.0)
```
