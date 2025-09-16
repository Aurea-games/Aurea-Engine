-- Create the Aurea-Engine-Test project
target("test")
    add_files("**.cpp")
    set_kind("binary")
    add_deps("Aurea-Engine")
    add_packages("catch2", "boost", "fmt", "spdlog", "openmp")
