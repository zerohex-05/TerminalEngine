project('terminal', 'cpp', default_options : ['cpp_std=c++20', 'warning_level=3'])

incdir = include_directories('include')

sdl3_dep = dependency('sdl3')

terminal_lib = library('terminal', 'source/engine.cpp', include_directories : incdir, dependencies : [sdl3_dep] )
terminal_dep = declare_dependency(include_directories : incdir, link_with : terminal_lib)