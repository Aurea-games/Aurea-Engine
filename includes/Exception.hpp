/*
** File: Exception.hpp                                                         *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: File used to quickly instantiate new exceptions
** -----                                                                       *
** Last Modified: Mon Sep 15 2025                                              *
** Modified By: GlassAlo                                                       *
** -----                                                                       *
** Copyright (c) 2025 Aurea-Games                                              *
** -----                                                                       *
** HISTORY:                                                                    *
** Date      	By	Comments *
** ----------	---
*---------------------------------------------------------  *
*/

#ifndef EXCEPTIONS_HPP

    #define POPULATE_BASIC_EXCEPTION(name, exception)     \
    public:                                               \
        explicit name(char const *const message) throw()  \
            : exception(message)                          \
        {}                                                \
        explicit name(const std::string &message) throw() \
            : exception(message)                          \
        {}

    #define DEFINE_EXCEPTION_FROM(name, exception)        \
        class name : public exception                     \
        {                                                 \
                POPULATE_BASIC_EXCEPTION(name, exception) \
        }

    #define DEFINE_EXCEPTION(name) DEFINE_EXCEPTION_FROM(name, std::runtime_error)

#endif /* EXCEPTIONS_HPP */
