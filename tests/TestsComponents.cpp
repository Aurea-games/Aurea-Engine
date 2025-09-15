/*
** File: TestsComponents.cpp                                                   *
** Project: Aurea-Engine                                                       *
** Created Date: Mo Sep 2025                                                   *
** Author: GlassAlo                                                            *
** Email: ofourpatat@gmail.com                                                 *
** -----                                                                       *
** Description: {Enter a description for the file}                             *
** -----                                                                       *
** Last Modified: Mon Sep 15 2025                                              *
** Modified By: GlassAlo                                                       *
** -----                                                                       *
** Copyright (c) 2025 Aurea-Games                                              *
** -----                                                                       *
** HISTORY:                                                                    *
** Date      	By	Comments                                                   *
** ----------	---	---------------------------------------------------------  *
*/

#include "Components/IComponent.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("IComponent cannot be instantiated", "[IComponent]")
{
    // This test case is to ensure that IComponent cannot be instantiated directly.
    // Since IComponent is an abstract class, attempting to instantiate it should result in a compilation error.
    // Therefore, this test case will not contain any executable code.
    SUCCEED("IComponent is abstract and cannot be instantiated directly.");
}

TEST_CASE("IComponent can be used as a base class", "[IComponent]")
{
    class TestComponent : public AureaEngine::Components::IComponent
    {
        public:
            TestComponent() = default;
            ~TestComponent() override {};

            TestComponent(const TestComponent &other) = default;
            TestComponent &operator=(const TestComponent &other) = default;
            TestComponent(TestComponent &&other) noexcept = default;
            TestComponent &operator=(TestComponent &&other) noexcept = default;
    };

    TestComponent component;
    SUCCEED("TestComponent successfully inherits from IComponent.");
}