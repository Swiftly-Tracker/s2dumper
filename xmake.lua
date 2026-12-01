set_project("s2dumper")

set_languages("cxx23")

add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {outputdir = ".", lsp = "clangd"})

includes("vendor/s2sdk")

target("s2dumper")
    set_kind("binary")
    add_deps("s2sdk")
    add_rules("cpp_properties")

    set_optimize("fastest")
    set_symbols("debug")
    set_strip("none")

    add_files({
        "src/**.cpp",
        "vendor/safetyhook/safetyhook.cpp",
        "vendor/safetyhook/Zydis.c",
    })

    add_includedirs("vendor")

    if is_plat("windows") then
        add_links("vendor/s2binlib/s2binlib.lib")
    else
        add_links("vendor/s2binlib/libs2binlib.a")
    end
