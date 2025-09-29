/*
** File: World.hpp                                                             *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: {Enter a description for the file}                             *
** -----                                                                       *
** Last Modified: Mon Sep 29 2025                                              *
** Modified By: GlassAlo                                                       *
** -----                                                                       *
** Copyright (c) 2025 Aurea-Games                                              *
** -----                                                                       *
** HISTORY:                                                                    *
** Date      	By	Comments                                                   *
** ----------	---	---------------------------------------------------------  *
*/

#ifndef AUREA_WORLD_HPP
#define AUREA_WORLD_HPP

#include <cstdint>
#include <memory>
#include "Archetypes.hpp"
#include "ArchetypesSignature.hpp"
#include "ComponentID.hpp"
#include "EntityRecord.hpp"

namespace AureaEngine::Core {
    class World
    {
        public:
            Components::ComponentRegistry _componentRegistry;

            std::unordered_map<Archetypes::ArchetypeSignature, std::unique_ptr<Archetypes::Table>,
                               Archetypes::ArchetypeSignature::Hash>
                _tables;
            std::vector<Entity::EntityRecord> _entityRecords;
            std::vector<std::uint32_t> _freeEntityIndices;

            using Entity = std::uint64_t;
            constexpr static auto MAX_ENTITIES = 0x00FFFFFFFFFFFFFFULL;
            constexpr static auto MAX_GENERATION = 0xFFU;
            constexpr static auto SHIFT = 56U;
            static std::uint32_t entityIndex(Entity aEntity)
            {
                return static_cast<std::uint32_t>(aEntity & MAX_ENTITIES);
            }
            static std::uint8_t entityGeneration(Entity aEntity)
            {
                return static_cast<std::uint8_t>((aEntity >> SHIFT) & MAX_GENERATION);
            }
            static Entity makeEntity(std::uint32_t aIndex, std::uint8_t aGeneration)
            {
                return (static_cast<Entity>(aGeneration) << SHIFT) | aIndex;
            }

        public:
            World() = default;
            ~World() = default;
    };
} // namespace AureaEngine::Core
#endif // AUREA_WORLD_HPP