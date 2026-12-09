project('terminal', 'cpp', default_options : ['cpp_std=c++20', 'warning_level=3'])

incdir = include_directories('include')

terminal_lib = library('terminal', 'source/engine.cpp', include_directories : incdir)
terminal_dep = declare_dependency(include_directories : incdir, link_with : terminal_lib)