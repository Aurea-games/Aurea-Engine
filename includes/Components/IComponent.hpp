/*
** File: Component.hpp                                                         *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: IComponent interface for all components. Exists to reduce compile time *
** -----                                                                       *
** Last Modified: Mon Sep 22 2025                                              *
** Modified By: GlassAlo                                                       *
** -----                                                                       *
** Copyright (c) 2025 Aurea-Games                                              *
** -----                                                                       *
** HISTORY:                                                                    *
** Date      	By	Comments                                                   *
** ----------	---	---------------------------------------------------------  *
*/

#ifndef AUREA_ICOMPONENT_HPP
#define AUREA_ICOMPONENT_HPP

#include <type_traits>

namespace AureaEngine::Components {
    struct IComponent
    {
        public:
            IComponent() = default;
            virtual ~IComponent() = default;

            IComponent(const IComponent &other) = default;
            IComponent &operator=(const IComponent &other) = default;
            IComponent(IComponent &&other) noexcept = default;
            IComponent &operator=(IComponent &&other) noexcept = default;
    };

    template<typename T>
    concept ComponentType = std::is_base_of_v<IComponent, T>;
} // namespace AureaEngine::Components
#endif // AUREA_ICOMPONENT_HPP
