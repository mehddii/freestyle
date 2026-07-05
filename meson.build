project(
  'freestyle',
  'c',
  default_options: [
    'c_std=c23',
  ]
)

add_project_arguments(
  '-DWLR_USE_UNSTABLE',
  '-D_POSIX_C_SOURCE=202405',
  language: 'c'
)

wlroots = dependency(
  'wlroots-0.21',
)

wayland_server = dependency(
  'wayland-server'
)

wayland = dependency(
  'wayland-protocols'
)

subdir('src')

include = include_directories('include')

executable(
  meson.project_name(),
  freestyle_src,
  include_directories: [include],
  dependencies: [
    wlroots,
    wayland_server,
    wayland
  ]
)
