set_project("cat_nipped")
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")
add_requires("raylib")

target("cat_nipped")
    set_kind("binary")
    add_files("src/*.c")
    add_files("src/gameplay/*.c")
	add_includedirs("include")
	add_cflags("-Wall", "-Wextra")
    add_packages("raylib")
    set_languages("c23")
	if is_mode("debug") then
		add_defines("DEBUG")
	end
	if is_mode("release") then
		set_optimize("faster")
	end
	if is_plat("wasm") then
		add_defines("PLATFORM_WEB")
		set_extension(".html")
		add_ldflags("-sUSE_GLFW=3", "-sALLOW_MEMORY_GROWTH=1", "--shell-file", "src/third-party/minishell.html", {force = true})
	else
		add_defines("PLATFORM_DESKTOP")
	end

