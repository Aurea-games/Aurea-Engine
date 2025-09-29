/*
** File: EntityRecord.hpp                                                      *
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

#ifndef AUREA_ENTITYRECORD_HPP
#define AUREA_ENTITYRECORD_HPP

#include <bitset>
#include <cstdint>

namespace AureaEngine::Archetypes {
    class Table;
}

namespace AureaEngine::Entity {
    constexpr std::uint8_t MAX_OPTIONS = 64;
    constexpr std::uint8_t IS_ALIVE = 0;

    struct EntityRecord
    {
        public:
            Archetypes::Table *_table {nullptr};
            std::uint32_t _rowIndex {0};
            std::uint8_t _generation {0};
            std::bitset<MAX_OPTIONS> _entityOptions {0};

        public:
            EntityRecord()
            {
                _entityOptions.set(IS_ALIVE);
            }
    };
} // namespace AureaEngine::Entity
#endif // AUREA_ENTITYRECORD_HPP