/*
** File: ArchetypesSignature.hpp                                                        *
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

#ifndef AUREA_ARCHETYPESSIGNATURE_HPP
#define AUREA_ARCHETYPESSIGNATURE_HPP

#include <boost/range/algorithm/sort.hpp>
#include <boost/range/algorithm/unique.hpp>
#include <vector>
#include "ComponentID.hpp"
#include <boost/range/algorithm/binary_search.hpp>
#include <boost/range/algorithm/lower_bound.hpp>

namespace AureaEngine::Archetypes {
    class ArchetypeSignature
    {
        public:
            std::vector<Components::ComponentID> _componentIDs;

        public:
            void normalize()
            {
                boost::range::sort(_componentIDs);
                auto last = boost::range::unique(_componentIDs);
                _componentIDs.erase(last.begin(), last.end());
            }

            [[nodiscard]] bool contains(Components::ComponentID aIdx) const
            {
                return boost::range::binary_search(_componentIDs, aIdx);
            }

            [[nodiscard]] ArchetypeSignature add(Components::ComponentID aIdx) const
            {
                ArchetypeSignature newSignature = *this;

                auto itx = boost::range::lower_bound(newSignature._componentIDs, aIdx);
                if (itx == newSignature._componentIDs.end() || *itx != aIdx) {
                    newSignature._componentIDs.insert(itx, aIdx);
                }
                return newSignature;
            }

            [[nodiscard]] ArchetypeSignature remove(Components::ComponentID aIdx) const
            {
                ArchetypeSignature newSignature = *this;

                auto itx = boost::range::lower_bound(newSignature._componentIDs, aIdx);
                if (itx != newSignature._componentIDs.end() && *itx == aIdx) {
                    newSignature._componentIDs.erase(itx);
                }
                return newSignature;
            }

            [[nodiscard]] bool operator==(const ArchetypeSignature &aOther) const
            {
                return _componentIDs == aOther._componentIDs;
            }

            struct Hash
            {
                    constexpr static std::size_t seed = 1469598103934665603ULL;
                    constexpr static std::size_t prime = 0x9e3779b97f4a7c15ULL;
                    constexpr static std::size_t shift_amount = 6;
                    constexpr static std::size_t shift_amount_off = 2;

                    std::size_t operator()(const ArchetypeSignature &aSignature) const
                    {
                        std::size_t hash = seed;
                        for (const auto &idx : aSignature._componentIDs) {
                            hash ^= static_cast<std::size_t>(idx) + prime + (hash << shift_amount)
                                    + (hash >> shift_amount_off);
                        }
                        return hash;
                    }
            };
    };

} // namespace AureaEngine::Archetypes
#endif // AUREA_ARCHETYPESSIGNATURE_HPP