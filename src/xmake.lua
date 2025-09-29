-- Create the Aurea-Engine library project
target("Aurea-Engine")
    set_kind("static")
    add_files("**.cpp")
    add_packages("boost", "spdlog", "fmt", "openmp")
    add_includedirs("../includes", "../includes/Archetypes", "../includes/Entities", "../includes/Components", "../includes/Core", {public = true})

