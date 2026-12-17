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
glad_dep = subproject('glad').get_variable('glad_dep')
glm_dep = dependency('glm')

ozz_opts = cmake.subproject_options()
ozz_opts.add_cmake_defines({
  'CMAKE_BUILD_TYPE'                : 'Release',
  'CMAKE_POSITION_INDEPENDENT_CODE' : 'ON',
  'ozz_build_samples'               : 'OFF',
  'ozz_build_howtos'                : 'OFF',
  'ozz_build_tests'                 : 'OFF',
  'ozz_build_tools'                 : 'OFF',
  'ozz_build_gltf'                  : 'OFF',
  'ozz_build_fbx'                   : 'OFF',
  'ozz_build_data'                  : 'OFF',
})
ozz = cmake.subproject('ozz-animation', options : ozz_opts)
ozz_dep = ozz.dependency('ozz_animation')
ozz_offline = ozz.dependency('ozz_animation_offline')

terminal_lib = library('terminal', sources, include_directories : incdir, dependencies : [sdl3_dep, opengl_dep, glad_dep, glm_dep, ozz_dep, ozz_offline] )
terminal_dep = declare_dependency(include_directories : incdir, link_with : terminal_lib, dependencies : [glm_dep, ozz_dep, ozz_offline])
