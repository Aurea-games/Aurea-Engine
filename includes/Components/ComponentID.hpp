/*
** File: ComponentID.hpp                                                       *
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

#ifndef AUREA_COMPONENTID_HPP
#define AUREA_COMPONENTID_HPP
#include <cstdint>
#include <string>
#include <typeindex>
#include <unordered_map>

namespace AureaEngine::Components {
    using ComponentID = std::uint64_t;
    constexpr ComponentID INVALID_COMPONENT_ID = 0;

    struct ComponentMetaType
    {
        public:
            std::size_t _size {};
            std::size_t _alignment {};
            std::string _name;
    };

    class ComponentRegistry
    {
        public:
            std::unordered_map<std::type_index, ComponentID> _typeToID;
            std::unordered_map<ComponentID, ComponentMetaType> _idToMeta;
            ComponentID _nextID {1};

        public:
            template<typename ComponentType>
            ComponentID registerComponent()
            {
                std::type_index typeIndex(typeid(ComponentType));
                auto iterator = _typeToID.find(typeIndex);
                if (iterator != _typeToID.end()) {
                    return iterator->second;
                }
                ComponentID newID = _nextID++;
                _typeToID.emplace(typeIndex, newID);
                _idToMeta.emplace(newID, ComponentMetaType {._size = sizeof(ComponentType),
                                                            ._alignment = alignof(ComponentType),
                                                            ._name = typeIndex.name()});
                return newID;
            }

            const ComponentMetaType *getComponentMeta(ComponentID aIdx) const
            {
                auto iterator = _idToMeta.find(aIdx);
                if (iterator != _idToMeta.end()) {
                    return &iterator->second;
                }
                return nullptr;
            }
    };
} // namespace AureaEngine::Components
#endif // AUREA_COMPONENTID_HPP