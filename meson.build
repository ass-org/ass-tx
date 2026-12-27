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

# NOTE: Meson is used for Linux builds; meta/targets.toml is the single source of truth across all OSes.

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
_manage_py = '../ass/manage.py'
tx_sources = files(run_command('python3', _manage_py, 'targets', 'meta/targets.toml', 'ass-tx', 'linux', check: true).stdout().strip().split('\n'))
tx_ui_sources = files(run_command('python3', _manage_py, 'targets', 'meta/targets.toml', 'ass-tx-ui', 'linux', check: true).stdout().strip().split('\n'))

sdl3_dep = dependency('sdl3', required: true)
if fs.is_dir('../ass-sdk/include')
  sdk_inc_path = '../ass-sdk/include'
elif fs.is_dir('../install/ass-sdk/include')
  sdk_inc_path = '../install/ass-sdk/include'
else
  sdk_inc_path = '../prebuilt/ass-sdk/include'
endif
tx_inc = include_directories('meta', sdk_inc_path)

tx_exe = executable(
  'ass-tx',
  tx_sources,
  include_directories: tx_inc,
  c_args: ['-D_GNU_SOURCE'],
  dependencies: [sdl3_dep],
  build_rpath: '$ORIGIN',
  install: true,
)

tx_ui_exe = executable(
  'ass-tx-ui',
  tx_ui_sources,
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
