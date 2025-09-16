/*
** File: ComponentArray.hpp                                                     *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: {Enter a description for the file}                             *
** -----                                                                       *
** Last Modified: Tue Sep 16 2025                                              *
** Modified By: GlassAlo                                                       *
** -----                                                                       *
** Copyright (c) 2025 Aurea-Games                                              *
** -----                                                                       *
** HISTORY:                                                                    *
** Date      	By	Comments                                                   *
** ----------	---	---------------------------------------------------------  *
*/

#ifndef AUREA_COMPONENTARRAY_HPP
#define AUREA_COMPONENTARRAY_HPP

#include <optional>
#include <vector>
#include "Exception.hpp"
#include "IComponent.hpp"

namespace AureaEngine::Components {
    DEFINE_EXCEPTION(ComponentArrayException);
    DEFINE_EXCEPTION_FROM(ComponentArrayOutOfRangeException, ComponentArrayException);
    DEFINE_EXCEPTION_FROM(ComponentArrayIsEmptyException, ComponentArrayException);

    class IComponentArray
    {
        public:
            IComponentArray() = default;
            virtual ~IComponentArray() = default;

            IComponentArray(const IComponentArray &other) = default;
            IComponentArray &operator=(const IComponentArray &other) = default;
            IComponentArray(IComponentArray &&other) noexcept = default;
            IComponentArray &operator=(IComponentArray &&other) noexcept = default;

            /**
             * @brief Get the number of components in the array.
             *
             * @return size_t The number of components in the array.
             */
            [[nodiscard]] virtual size_t size() const noexcept = 0;
            /**
             * @brief Check if the array is empty.
             *
             * @return true if the array is empty, false otherwise.
             */
            [[nodiscard]] virtual bool isEmpty() const noexcept = 0;

            /**
             * @brief Initialize the component at the given index. Initializes to std::nullopt. If the index is out of
             * range, the array is resized to accommodate the index.
             *
             * @param aIndex The index of the component to initialize.
             */
            virtual void init(size_t aIndex) noexcept = 0;
            /**
             * @brief Remove the component at the given index. The component is set to std::nullopt.
             *
             * @param aIndex The index of the component to remove.
             */
            virtual void remove(size_t aIndex) noexcept = 0;
            /**
             * @brief Remove the components in the given range [aStart, aEnd]. The components are set to std::nullopt.
             *
             * @param aStart The start index of the range to remove.
             * @param aEnd The end index of the range to remove.
             */
            virtual void remove(size_t aStart, size_t aEnd) noexcept = 0;
            /**
             * @brief Clear all components from the array.
             *
             */
            virtual void clear() noexcept = 0;
    };

    template<ComponentType Comp>
    class ComponentArray final : public IComponentArray
    {
#pragma region TypeAliases
        public:
            using compRef = Comp &;
            using compForward = Comp &&;
            using constCompRef = const Comp &;
            using compPtr = Comp *;
            using constCompPtr = const compPtr;
            using optComp = std::optional<Comp>;
            using constOptCompPtr = const std::optional<Comp>;
            using optCompRef = optComp &;
            using constOptCompRef = const optComp &;
            using vectOptComp = std::vector<optComp>;
            using constVectOptComp = const vectOptComp &;
            using vectOptCompIndex = typename vectOptComp::size_type;
            using vectIterator = typename vectOptComp::iterator;
            using constVectIterator = typename vectOptComp::const_iterator;
#pragma endregion TypeAliases

#pragma region Attributes
        private:
            vectOptComp _componentArray;

#pragma endregion Attributes

        public:
#pragma region Contructors & Destructors
            ComponentArray() = default;
            ~ComponentArray() final = default;

            ComponentArray(const ComponentArray &aOther) = default;
            ComponentArray &operator=(const ComponentArray &aOther) = default;
            ComponentArray(ComponentArray &&aOther) noexcept = default;
            ComponentArray &operator=(ComponentArray &&aOther) noexcept = default;
#pragma endregion Contructors &Destructors

#pragma region Operators
            /**
             * @brief Access the component at the given index.
             *
             * @param aIndex The index of the component to access.
             * @return compRef A reference to the component at the given index.
             * @throws ComponentArrayOutOfRangeException if the index is out of range.
             * @throws ComponentArrayIsEmptyException if there is no component at the given index.
             */
            compRef operator[](vectOptCompIndex aIndex)
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::operator[]: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::operator[]: "
                                                         + std::to_string(aIndex));
                }

                return _componentArray[aIndex].value();
            }

            /**
             * @brief Access the component at the given index (const version).
             *
             * @param aIndex The index of the component to access.
             * @return constCompRef A const reference to the component at the given index.
             * @throws ComponentArrayOutOfRangeException if the index is out of range.
             * @throws ComponentArrayIsEmptyException if there is no component at the given index.
             */
            constCompRef operator[](vectOptCompIndex aIndex) const
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::operator[]: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::operator[]: "
                                                         + std::to_string(aIndex));
                }

                return _componentArray[aIndex].value();
            }
#pragma endregion Operators

#pragma region Methods Utils
            /// @brief Get the number of components in the array.
            /// @return vectOptCompIndex The number of components in the array.
            vectOptCompIndex size() const noexcept final
            {
                return _componentArray.size();
            }

            /// @brief Check if the array is empty.
            /// @return true if the array is empty, false otherwise.
            [[nodiscard]] bool isEmpty() const noexcept final
            {
                return _componentArray.empty();
            }

            /// @brief Check if there is a component at the given index.
            /// @param aIndex The index to check.
            /// @return true if there is a component at the given index, false otherwise.
            bool has(vectOptCompIndex aIndex) const noexcept
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    return false;
                }
                return _componentArray[aIndex].has_value();
            }
#pragma endregion Methods Utils

#pragma region Methods Accessors
            /**
             * @brief Access the component at the given index.
             *
             * @param aIndex The index of the component to access.
             * @return compRef A reference to the component at the given index.
             * @throws ComponentArrayOutOfRangeException if the index is out of range.
             * @throws ComponentArrayIsEmptyException if there is no component at the given index.
             */
            compRef get(vectOptCompIndex aIndex)
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::at: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::at: "
                                                         + std::to_string(aIndex));
                }

                return _componentArray[aIndex].value();
            }

            /**
             * @brief Access the component at the given index.
             *
             * @param aIndex The index of the component to access.
             * @return constCompRef A const reference to the component at the given index.
             * @throws ComponentArrayOutOfRangeException if the index is out of range.
             * @throws ComponentArrayIsEmptyException if there is no component at the given index.
             */
            constCompRef get(vectOptCompIndex aIndex) const
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::at: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::at: "
                                                         + std::to_string(aIndex));
                }

                return _componentArray[aIndex].value();
            }

            /**
             * @brief Get the optional component at the given index.
             *
             * @param aIndex The index of the component to access.
             * @return optCompRef A reference to the optional component at the given index.
             */
            optCompRef getOpt(vectOptCompIndex aIndex)
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::getOpt: "
                                                            + std::to_string(aIndex));
                }
                return _componentArray[aIndex];
            }

            /**
             * @brief Get the optional component at the given index (const version).
             *
             * @param aIndex The index of the component to access.
             * @return constOptCompRef A const reference to the optional component at the given index.
             */
            constOptCompRef getOpt(vectOptCompIndex aIndex) const
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::getOpt: "
                                                            + std::to_string(aIndex));
                }
                return _componentArray[aIndex];
            }

            /**
             * @brief Get the component at the given index. The component is removed from the array.
             *
             * @param aIndex The index of the component to access.
             * @return compRef A reference to the component at the given index.
             */
            compRef pop(vectOptCompIndex aIndex)
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::pop: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::pop: "
                                                         + std::to_string(aIndex));
                }

                compRef comp = _componentArray[aIndex].value();
                _componentArray[aIndex].reset();
                return comp;
            }

            /**
             * @brief Get the component at the given index (const version). The component is removed from the array.
             *
             * @param aIndex The index of the component to access.
             * @return constCompRef A const reference to the component at the given index.
             */
            constCompRef pop(vectOptCompIndex aIndex) const
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::pop: "
                                                            + std::to_string(aIndex));
                }
                if (!_componentArray[aIndex].has_value()) {
                    throw ComponentArrayIsEmptyException("No component at this index in ComponentArray::pop: "
                                                         + std::to_string(aIndex));
                }

                constCompRef comp = _componentArray[aIndex].value();
                _componentArray[aIndex].reset();
                return comp;
            }
#pragma endregion Methods Accessors

#pragma region Methods Modifiers
            /**
             * @brief Set the component at the given index.
             *
             * @param aIndex The index of the component to set.
             * @param aComponent The component to set.
             * @throws ComponentArrayOutOfRangeException if the index is out of range.
             */
            void set(vectOptCompIndex aIndex, compForward aComponent)
            {
                if (aIndex >= _componentArray.size() || aIndex < 0) {
                    throw ComponentArrayOutOfRangeException("Index out of range in ComponentArray::set: "
                                                            + std::to_string(aIndex));
                }
                _componentArray[aIndex] = std::forward<Comp>(aComponent);
            }

            /**
             * @brief Initialize the component at the given index. Initializes to std::nullopt.
             * If the index is out of range, the array is resized to accommodate the index.
             *
             * @param aIndex The index of the component to initialize.
             */
            void init(vectOptCompIndex aIndex) noexcept
            {
                if (aIndex >= _componentArray.size()) {
                    _componentArray.resize(aIndex + 1, std::nullopt);
                }
            }

            /**
             * @brief Initialize and set the component at the given index.
             * If the index is out of range, the array is resized to accommodate the index.
             *
             * @param aIndex The index of the component to initialize and set.
             * @param aComponent The component to set.
             * @return compRef A reference to the component at the given index.
             */
            compRef init(vectOptCompIndex aIndex, compForward aComponent) noexcept
            {
                this->init(aIndex);
                _componentArray[aIndex] = std::forward<Comp>(aComponent);
                return _componentArray[aIndex].value();
            }

            /**
             * @brief Emplace a new component at the given index.
             * If the index is out of range, the array is resized to accommodate the index.
             *
             * @param aIndex The index of the component to emplace.
             * @param aArgs The arguments to forward to the component's constructor.
             * @return compRef A reference to the component at the given index.
             */
            template<typename... Args>
            compRef emplace(vectOptCompIndex aIndex, Args &&...aArgs) noexcept
            {
                this->init(aIndex);
                _componentArray[aIndex].emplace(Comp(std::forward<Args>(aArgs)...));
                return _componentArray[aIndex].value();
            }

            /**
             * @brief Add a new component to the end of the array.
             *
             * @param aComponent The component to add.
             * @return compRef A reference to the newly added component.
             */
            compRef add(compForward aComponent) noexcept
            {
                _componentArray.emplace_back(std::forward<Comp>(aComponent));
                return _componentArray.back().value();
            }
#pragma endregion Methods Modifiers

#pragma region Methods Remove
            /**
             * @brief Remove the component at the given index. The component is set to std::nullopt.
             *
             * @param aIndex The index of the component to remove.
             */
            void remove(vectOptCompIndex aIndex) noexcept
            {
                if (aIndex < _componentArray.size() && aIndex >= 0) {
                    _componentArray[aIndex].reset();
                }
            }

            /**
             * @brief Remove the components in the given range [aStart, aEnd]. The components are set to std::nullopt.
             * If aStart is less than 0, it is set to 0. If aEnd is greater than or equal to the size of the array,
             * it is set to size - 1. If aStart is greater than aEnd, no components are removed.
             *
             * @param aStart The start index of the range to remove.
             * @param aEnd The end index of the range to remove.
             */
            void remove(vectOptCompIndex aStart, vectOptCompIndex aEnd) noexcept
            {
                if (aStart < 0) {
                    aStart = 0;
                }
                if (aEnd >= _componentArray.size()) {
                    aEnd = _componentArray.size() - 1;
                }
                if (aStart == 0 && aEnd == _componentArray.size()) {
                    this->clear();
                    return;
                }

                if (aStart <= aEnd) {
#pragma omp parallel for schedule(dynamic) default(none) shared(aStart, aEnd)
                    for (vectOptCompIndex i = aStart; i <= aEnd; ++i) {
                        _componentArray[i].reset();
                    }
                }
            }

            /// @brief Clear the component array.
            void clear() noexcept final
            {
                _componentArray.clear();
            }
#pragma endregion Methods Remove
#pragma region Iterators
            /// @brief Get an iterator to the beginning of the component array.
            /// @return vectIterator An iterator to the beginning of the component array.
            vectIterator begin() noexcept
            {
                return _componentArray.begin();
            }

            /// @brief Get a const iterator to the beginning of the component array.
            /// @return constVectIterator A const iterator to the beginning of the component array.
            constVectIterator begin() const noexcept
            {
                return _componentArray.begin();
            }

            /// @brief Get an iterator to the end of the component array.
            /// @return vectIterator An iterator to the end of the component array.
            vectIterator end() noexcept
            {
                return _componentArray.end();
            }

            /// @brief Get a const iterator to the end of the component array.
            /// @return constVectIterator A const iterator to the end of the component array.
            constVectIterator end() const noexcept
            {
                return _componentArray.end();
            }

            /// @brief Get a const iterator to the beginning of the component array.
            /// @return constVectIterator A const iterator to the beginning of the component array.
            constVectIterator cbegin() const noexcept
            {
                return _componentArray.cbegin();
            }

            /// @brief Get a const iterator to the end of the component array.
            /// @return constVectIterator A const iterator to the end of the component array.
            constVectIterator cend() const noexcept
            {
                return _componentArray.cend();
            }
#pragma endregion Iterators
    };
} // namespace AureaEngine::Components

#endif // AUREA_COMPONENTARRAY_HPP