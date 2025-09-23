/*
** File: ComponentArray.hpp                                                     *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: Sparse array to store components of the same type.
** Using 3 vectors to store the data, one for the actual data, one for the sparse array and one for the dense array.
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

#ifndef AUREA_COMPONENTARRAY_HPP
#define AUREA_COMPONENTARRAY_HPP

#include <cstddef>
#include <cstdint>
#include <vector>
#include "Exception.hpp"
#include "IComponent.hpp"
#include <boost/container/small_vector.hpp>
#include <boost/pool/pool_alloc.hpp>
#include <memory_resource>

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

    template<Components::ComponentType Comp, std::size_t SmallSparseN = 0, std::size_t SmallDenseN = 0,
             std::size_t SmallDataN = 0>
    class ComponentArray : public IComponentArray
    {
        public:
            using compRef = Comp &;
            using constCompRef = const Comp &;
            using compRRef = Comp &&;
            using index = std::uint32_t;
            using sizeType = std::size_t;

            using idxAllocator = std::pmr::polymorphic_allocator<index>;
            using compAllocator = std::pmr::polymorphic_allocator<Comp>;

            using sparseVector = std::conditional_t<SmallSparseN == 0, std::pmr::vector<index>,
                                                    boost::container::small_vector<index, SmallSparseN, idxAllocator>>;
            using denseVector = std::conditional_t<SmallDenseN == 0, std::pmr::vector<index>,
                                                   boost::container::small_vector<index, SmallDenseN, idxAllocator>>;
            using dataVector = std::conditional_t<SmallDataN == 0, std::pmr::vector<Comp>,
                                                  boost::container::small_vector<Comp, SmallDataN, compAllocator>>;

            static constexpr index npos = static_cast<index>(-1);

        private:
            sparseVector _sparse;
            denseVector _dense;
            dataVector _data;

            std::pmr::unsynchronized_pool_resource _poolResource;
            std::pmr::memory_resource *_memoryResource {};

            sizeType _sparseChunkSize;
            sizeType _denseChunkSize;
            sizeType _dataChunkSize;

        public:
            /**
             * @brief Construct a new Component Array object
             *
             * @param aSparseChunkSize The chunk size to use when resizing the sparse array. Default is 64.
             * @param aDenseChunkSize The chunk size to use when resizing the dense array. Default is 64.
             * @param aDataChunkSize The chunk size to use when resizing the data array. Default is 64.
             * @param aMemoryResource The memory resource to use for allocations. Default is nullptr, which uses the
             * default memory resource.
             */
            explicit ComponentArray(sizeType aSparseChunkSize = 64, sizeType aDenseChunkSize = 64,
                                    sizeType aDataChunkSize = 64,
                                    std::pmr::memory_resource *aMemoryResource = std::pmr::get_default_resource())
                : _poolResource(aMemoryResource),
                  _memoryResource(&_poolResource),
                  _sparseChunkSize(aSparseChunkSize),
                  _denseChunkSize(aDenseChunkSize),
                  _dataChunkSize(aDataChunkSize),
                  _sparse(idxAllocator(_memoryResource)),
                  _dense(idxAllocator(_memoryResource)),
                  _data(compAllocator(_memoryResource))
            {}

            ~ComponentArray() override = default;

            ComponentArray(const ComponentArray &other) = delete;
            ComponentArray &operator=(const ComponentArray &other) = delete;
            ComponentArray(ComponentArray &&other) noexcept = delete;
            ComponentArray &operator=(ComponentArray &&other) noexcept = delete;

            /**
             * @brief Get the number of components in the array.
             *
             * @return size_t The number of components in the array.
             */
            [[nodiscard]] sizeType size() const noexcept override
            {
                return _data.size();
            }

            /**
             * @brief Check if the array is empty.
             *
             * @return true if the array is empty, false otherwise.
             */
            [[nodiscard]] bool isEmpty() const noexcept override
            {
                return _data.empty();
            }
    }; // namespace AureaEngine::Components

} // namespace AureaEngine::Components
#endif // AUREA_COMPONENTARRAY_HPP