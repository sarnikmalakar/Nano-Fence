-- xmake.lua
set_project("NanoFence")
set_version("1.0.0")

add_rules("mode.release")

-- Explicitly require benchmark compiled in release mode without debug assertions
add_requires("benchmark", {configs = {debug = false}})

target("nanofence")
    set_kind("binary")
    set_languages("c++20")
    
    add_files("src/*.cpp")
    add_files("src/core/*.cpp")
    add_files("src/platform/*.cpp")
    add_files("src/benchmarks/*.cpp")
    add_files("src/network/*.cpp")
    
    add_includedirs("src")
    
    add_cxflags("-march=native", "-O3", "-fomit-frame-pointer", "-Wall", "-Wextra")
    add_syslinks("pthread", "numa")
    
    add_packages("benchmark")