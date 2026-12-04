set_project("blendjam_game")
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")
add_requires("raylib", "raygui")

target("blendjam_game")
    set_kind("binary")
    add_files("src/*.c")
	add_includedirs("include")
	add_cflags("-Wall", "-Wextra")
    add_packages("raylib", "raygui")
    set_languages("c23")
	if is_mode("debug") then
		add_defines("DEBUG")
	end
	if is_mode("release") then
		set_optimize("faster")
	end
