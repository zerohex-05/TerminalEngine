project('glad', 'c')

incdir = include_directories('include')

opengl_dep = dependency('gl')

glad_lib = library('glad', 'source/glad.c', include_directories : incdir, dependencies : [opengl_dep] )
glad_dep = declare_dependency(include_directories : incdir, link_with : glad_lib)
