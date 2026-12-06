# ASS TX - Meson Linux build
# This file is part of ASS.
#
# ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
# General Public License as published by the Free Software Foundation, either version 3 of the
# License, or (at your option) any later version.
#
# ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
# the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
# General Public License for more details.
#
# You should have received a copy of the Affero GNU General Public License along with ASS.
# If not, see <https://www.gnu.org/licenses/>
#
# Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.

project(
  'ass-tx',
  ['c', 'cpp'],
  version: files('VERSION'),
  default_options: ['c_std=gnu11', 'cpp_std=c++17', 'warning_level=2'],
)

if host_machine.system() != 'linux'
  error('Meson build is supported exclusively on Linux.')
endif

fs = import('fs')
sdl3_dep = dependency('sdl3', required: true)
if fs.is_dir('../ass-sdk/include')
  sdk_inc_path = '../ass-sdk/include'
elif fs.is_dir('../installs/ass-sdk/include')
  sdk_inc_path = '../installs/ass-sdk/include'
else
  sdk_inc_path = '../prebuilts/ass-sdk/include'
endif
tx_inc = include_directories('meta', sdk_inc_path)

tx_exe = executable(
  'ass-tx',
  ['src/tx/main.c'],
  include_directories: tx_inc,
  c_args: ['-D_GNU_SOURCE'],
  dependencies: [sdl3_dep],
  build_rpath: '$ORIGIN',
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
