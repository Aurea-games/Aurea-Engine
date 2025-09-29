/*
** File: Columns.hpp                                                           *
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

#ifndef AUREA_COLUMNS_HPP
#define AUREA_COLUMNS_HPP

#include <cstddef>
#include <vector>
#include "IComponent.hpp"

namespace AureaEngine::Archetypes {
    class IColumn
    {
        public:
            virtual ~IColumn() = default;

            /**
             * @brief Erases the element at the specified index.
             *
             * @param aIndex The index of the element to erase.
             */
            virtual void erase(std::size_t aIndex) = 0;

            /**
             * @brief Moves the element from another column to this column., Pushing it to the end of this column.
             *
             * @param aFrom The source column from which to move the element.
             * @param aIndex The index of the element in the source column to move.
             */
            virtual void movePushfrom(IColumn *aFrom, std::size_t aIndex) = 0;
            /**
             * @brief Pushes a new default-constructed element to the end of the column.
             */
            virtual void push() = 0;
    };

    template<Components::ComponentType T>
    class Column : public IColumn
    {
        public:
            std::vector<T> _data;

        public:
            void erase(std::size_t aIndex) override
            {
                if (aIndex + 1 != _data.size()) {
                    std::swap(_data[aIndex], _data.back());
                }
            }

            void movePushfrom(IColumn *aFrom, std::size_t aIndex) override
            {
                auto fromColumn = static_cast<Column<T> *>(aFrom);

                if (fromColumn) {
                    _data.push_back(std::move(fromColumn->_data[aIndex]));
                }
            }

            void push() override
            {
                _data.emplace_back(T {});
            }
    };
} // namespace AureaEngine::Archetypes
#endif // AUREA_COLUMNS_HPP