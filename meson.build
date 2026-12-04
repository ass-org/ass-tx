# ASS TX - Meson Linux build
project(
  'ass-tx',
  ['c', 'cpp'],
  version: files('VERSION'),
  default_options: ['c_std=gnu11', 'cpp_std=c++17', 'warning_level=2'],
)

if host_machine.system() != 'linux'
  error('Meson build is supported exclusively on Linux.')
endif

sdl3_dep = dependency('sdl3', required: true)
tx_inc = include_directories('meta', '../ass-sdk/include')

tx_exe = executable(
  'ass-tx',
  ['src/tx/main.c'],
  include_directories: tx_inc,
  c_args: ['-D_GNU_SOURCE'],
  install: true,
)

tx_ui_exe = executable(
  'ass-tx-ui',
  ['src/tx_ui/main.c'],
  include_directories: tx_inc,
  c_args: ['-D_GNU_SOURCE'],
  dependencies: [sdl3_dep],
  build_rpath: '$ORIGIN',
  install: true,
)

test('tx_version', tx_exe, args: ['--version'])
test('tx_self_test', tx_exe, args: ['--self-test'])
test('tx_ui_version', tx_ui_exe, args: ['--version'])
test('tx_ui_self_test', tx_ui_exe, args: ['--self-test'])
