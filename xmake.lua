add_rules("mode.debug", "mode.release")

add_requires("aargh", {system = false})

target("steam-workshop-linker-incremental-exclusion")
    set_kind("binary")
    add_files("src/*.c")
    add_includedirs("src/")
    add_headerfiles("src/SWLIE.h")
    add_files("src/**/*.c")

    add_packages("aargh")

