set_project("Aurea-Engine")
add_requires("catch2", "boost", "fmt", "spdlog", "openmp", {system = false})
set_warnings("allextra", "pedantic", "more")
set_targetdir("bin")
set_languages("c++23")

target("Aurea-Engine")
target("test")

-- Add the -std=c++23 flag
if is_plat("windows") then
    add_defines("_CRT_SECURE_NO_WARNINGS")
    add_toolchains("msvc")
    add_cxflags("/openmp", {force = true})
    add_syslinks("ws2_32", "user32", "gdi32", "winspool", "shell32", "ole32", "oleaut32", "uuid", "comdlg32", "advapi32")
else
    add_toolchains("clang")
    add_cxxflags("-lstdc++")
    add_syslinks("pthread")
    add_cxflags("-fopenmp", {force = true})
    add_ldflags("-fopenmp", {force = true})
end

-- Set the build modes
-- If the mode is debug, set the optimization to none and the symbols to debug
if is_mode("debug") then
    set_optimize("none")
    set_symbols("debug")
end
-- If the mode is release, set the optimization to fastest and the symbols to hidden
if is_mode("release") then
    set_optimize("fastest")
    set_symbols("hidden")
end

set_languages("cxx23")
add_rules("mode.debug", "mode.release")

includes("src")
includes("tests")
add_includedirs("includes", "includes/Archetypes", "includes/Entities", "includes/Components", "includes/Core", {public = true})
