project('terminal', 'cpp', default_options : ['cpp_std=c++20', 'warning_level=3'])

cmake = import('cmake')

incdir = include_directories('include')
sources = files(
  'source/engine.cpp',
  'source/time.cpp',
  'source/assets.cpp',
  'source/input.cpp',
  'source/vectors.cpp',
  'source/camera.cpp',
  'source/graphics/shader.cpp',
  'source/graphics/buffers.cpp',
  'source/graphics/texture.cpp',
  'source/graphics/model.cpp',
  'source/graphics/skeletal.cpp',
  'source/components/entity.cpp',
  'source/components/character.cpp',
  'source/components/scene.cpp',
)

sdl3_dep = dependency('sdl3')
opengl_dep = dependency('gl')
opengl_assist_dep = subproject('opengl-assist').get_variable('opengl_assist_dep')
glm_dep = dependency('glm')

terminal_lib = library('terminal', sources, include_directories : incdir, dependencies : [sdl3_dep, opengl_dep, opengl_assist_dep, glm_dep] )
terminal_dep = declare_dependency(include_directories : incdir, link_with : terminal_lib, dependencies : [glm_dep])
