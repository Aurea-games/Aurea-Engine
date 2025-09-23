/*
** File: Helpers.hpp                                                           *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: {Enter a description for the file}                             *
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

#ifndef AUREA_HELPERS_HPP
#define AUREA_HELPERS_HPP
#include <algorithm>
#include <cstddef>

namespace AureaEngine::Utils {

    template<typename T>
    class Helpers
    {
        public:
            static constexpr std::size_t TargetChunkBytes =
                static_cast<const std::size_t>(64 * 1024); // 64KB target chunk size
            static constexpr std::size_t MinElements = 16; // Number of elements to allocate at minimum

            constexpr static std::size_t calcNbrElemsPerChunk(std::size_t atargetBytes = TargetChunkBytes,
                                                              std::size_t aMinNbr = MinElements) noexcept
            {
                const std::size_t sizeOfT = sizeof(T);
                return (sizeOfT != 0) ? std::max<std::size_t>(aMinNbr, atargetBytes / sizeOfT) : aMinNbr;
            }

            constexpr static std::size_t calculateChunkSizeToReserve(std::size_t aNewSize,
                                                                     std::size_t aChunkSize) noexcept
            {
                return (aChunkSize == 0) ? aNewSize : ((aNewSize + aChunkSize - 1) / aChunkSize) * aChunkSize;
            }
    };
} // namespace AureaEngine::Utils

#endif // AUREA_HELPERS_HPP