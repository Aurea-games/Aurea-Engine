# Aurea-Engine-ECS

- [Overview](#overview)
- [ECS?](#ecs)
- [ECS in the Aurea-Engine](#ecs-in-the-aurea-engine)
- [Features](#features)
- [Dependencies](#dependencies)
- [Getting Started](#getting-started)
- [How to use the ECS](#how-to-use-the-ecs)
- [Documentation](#documentation)
- [Contributing](#contributing)

## Overview
Aurea-Engine is a C++ Entity-Component-System (ECS) framework designed for high performance and flexibility in game development and simulations. It provides a robust architecture for managing entities, components, and systems, allowing developers to create complex applications with ease.

### ECS?
ECS stands for Entity Component System. It is a design pattern used in game development to organize entities (such as characters, objects, etc.) and their behaviors. In an ECS, entities are composed of one or more components, which define their properties and behaviors. Systems are then used to process the entities and their components, updating their state and behavior over time. This approach can make game development more modular and flexible, allowing for easier reuse of code and more efficient processing of game entities.

### ECS in the Aurea-Engine
In the Aurea-Engine, the ECS architecture is implemented with a focus on performance and ease of use. The framework provides a set of core classes and functions for managing entities, components, and systems, as well as a range of utilities for common tasks such as serialization, event handling, and debugging. The framework is designed to be extensible, allowing developers to easily add new components and systems as needed.
- **An Entity is represented by a unique identifier (ID)** and can have multiple components associated with it.
- **A Component is a data structure that holds specific properties or attributes of an entity**, such as position, velocity, or health.
- **A System is a processing unit that operates on entities with specific components**, updating their state and behavior over time.

### Features
- High performance: The framework is optimized for speed and efficiency, using CPU and GPU multi-threading, allowing for real-time processing of large numbers of entities and components.
- Flexible architecture: The ECS design pattern allows for easy reuse of code and modular development.
- Easy to use: The framework provides a simple and intuitive API for managing entities, components, and systems.
- Extensible: The framework is designed to be easily extended with new components and systems.
- Cross-platform: The framework is designed to work on multiple platforms, including Windows, Linux, and macOS.
- Modern C++: The framework is built using modern C++ features and best practices, ensuring code quality and maintainability.
- Open source: The framework is released under the MIT license, allowing for free use and modification.
- Comprehensive documentation: The framework includes detailed documentation and examples to help developers get started quickly.

### Dependencies
- C++20
- CMake
- XMake

All dependencies are managed using XMake's package manager.
- Boost
- spdlog
- fmt
- OpenMP
- Catch2 (for testing)

### Getting Started
To get started with the Aurea-Engine, follow these steps:
1. Clone the repository: `git clone git@github.com:Aurea-games/Aurea-Engine.git`
2. Navigate to the project directory: `cd Aurea-Engine`
3. Build the project using XMake: `xmake`
4. Run the tests to ensure everything is working correctly: `./bin/test`
5. Start developing your application using the ECS framework!

### How to use the ECS
1. Start by linking the Aurea-Engine library to your project.
2. Check the `tests` folder for examples of how to create entities, add components, and create systems or refer to the documentation in the `doc` folder.

### Documentation
The documentation for the Aurea-Engine is available in the `doc` folder. It includes detailed information on the framework's architecture, API reference, and examples of how to use the ECS as well as how this project was developed.

## Contributing
- Maxence Labourel - [GitHub](https://github.com/GlassAlo)

