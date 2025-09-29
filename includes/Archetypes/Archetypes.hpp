/*
** File: Archetypes.hpp                                                        *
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

#ifndef AUREA_ARCHETYPES_HPP
#define AUREA_ARCHETYPES_HPP

#include <memory>
#include <utility>
#include "ArchetypesSignature.hpp"
#include "Columns.hpp"
#include <unordered_map>

namespace AureaEngine::Core {
    class World;
}

namespace AureaEngine::Archetypes {
    class Table
    {
        public:
            Core::World *_world;
            ArchetypeSignature _signature;

            std::vector<std::uint64_t> _entityIDs;
            std::unordered_map<Components::ComponentID, std::unique_ptr<IColumn>> _columns;

            std::unordered_map<Components::ComponentID, Table *> _addComponentTables;
            std::unordered_map<Components::ComponentID, Table *> _removeComponentTables;

        public:
            explicit Table(Core::World *aWorld, ArchetypeSignature aSignature)
                : _world(aWorld),
                  _signature(std::move(aSignature))
            {}

            template<Components::ComponentType T>
            Column<T> *col(Components::ComponentID aID)
            {
                auto itx = _columns.find(aID);

                if (itx == _columns.end()) {
                    auto column = std::make_unique<Column<T>>();
                    Column<T> *ptr = column.get();
                    _columns.emplace(aID, std::move(column));
                    return ptr;
                }
                return static_cast<Column<T> *>(itx->second.get());
            }
    };
} // namespace AureaEngine::Archetypes

#endif // AUREA_ARCHETYPES_HPP