/*
** File: TestsComponentArray.cpp                                               *
** Project: Aurea-Engine                                                       *
** Created Date: Tu Sep 2025                                                   *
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

#include "Components/ComponentArray.hpp"
#include "Components/IComponent.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ComponentArray can be instantiated with a valid component type", "[ComponentArray]")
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

    AureaEngine::Components::ComponentArray<TestComponent> componentArray;
    SUCCEED("ComponentArray successfully instantiated with a valid component type.");
}

TEST_CASE("ComponentArray methods work as expected", "[ComponentArray]")
{
    class TestComponent : public AureaEngine::Components::IComponent
    {
        public:
            explicit TestComponent(int aId)
                : _id(aId)
            {}
            ~TestComponent() override {};

            TestComponent(const TestComponent &other) = default;
            TestComponent &operator=(const TestComponent &other) = default;
            TestComponent(TestComponent &&other) noexcept = default;
            TestComponent &operator=(TestComponent &&other) noexcept = default;

            int _id;
    };

    AureaEngine::Components::ComponentArray<TestComponent> componentArray;

    SECTION("Add and access components")
    {
        TestComponent comp1(1), comp2(2);
        componentArray.add(std::move(comp1));
        componentArray.add(std::move(comp2));

        REQUIRE(componentArray.size() == 2);
        REQUIRE(componentArray.has(0));
        REQUIRE(componentArray.has(1));
        REQUIRE(!componentArray.has(2));

        auto &retrievedComp1 = componentArray.get(0);
        auto &retrievedComp2 = componentArray.get(1);

        REQUIRE(retrievedComp1._id == 1);
        REQUIRE(retrievedComp2._id == 2);
    }

    SECTION("Remove components")
    {
        TestComponent comp1(1), comp2(2), comp3(3);
        componentArray.add(std::move(comp1));
        componentArray.add(std::move(comp2));
        componentArray.add(std::move(comp3));

        REQUIRE(componentArray.size() == 3);

        componentArray.remove(1);
        REQUIRE(componentArray.size() == 3); // Size remains the same, but index 1 is now empty
        REQUIRE(!componentArray.has(1));

        componentArray.remove(0, 2);
        REQUIRE(componentArray.size() == 3); // Size remains the same, but all indices are now empty
        REQUIRE(!componentArray.has(0));
        REQUIRE(!componentArray.has(2));
    }

    SECTION("Clear the component array")
    {
        TestComponent comp1(1), comp2(2);
        componentArray.add(std::move(comp1));
        componentArray.add(std::move(comp2));

        REQUIRE(componentArray.size() == 2);

        componentArray.clear();
        REQUIRE(componentArray.size() == 0);
    }
}
