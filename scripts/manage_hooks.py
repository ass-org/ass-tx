# ASS TX - manage.py per-project hooks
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

from pathlib import Path

from manage_lib.ass.ass_runtime import (
    prepare_ass_targets,
    stage_ffmpeg_runtime,
    stage_sdl_runtime,
)
from manage_lib.builders.build_helpers import (
    build_output_dir,
    configure_native_project,
    copy_file_to,
    doctor_native_project,
    find_built_artifact,
    get_project_install_dir,
    install_distro_project,
    make_native_project,
)
from manage_lib.core.utils import run_cmd

TARGETS = [
    {
        "name": "ass-tx",
        "kind": "exe",
        "sources": ["src/tx/main.c"],
        "include_dirs": ["meta", "../ass-sdk/include"],
        "frameworks": ["SDL3"],
    },
    {
        "name": "ass-tx-ui",
        "kind": "exe",
        "sources": ["src/tx_ui/main.c"],
        "include_dirs": ["meta", "../ass-sdk/include"],
        "frameworks": ["SDL3"],
    },
]


def do_doctor(context, proj, proj_dir: Path) -> None:
    doctor_native_project(context, proj)


def do_configure(context, proj, proj_dir: Path) -> None:
    configure_native_project(context, proj, proj_dir, TARGETS, target_enricher=prepare_ass_targets)


def do_make(context, proj, proj_dir: Path) -> None:
    make_native_project(context, proj, proj_dir)
    out = build_output_dir(context, proj_dir)
    stage_sdl_runtime(context, out)
    stage_ffmpeg_runtime(context, out)


def do_test(context, proj, proj_dir: Path) -> None:
    tx_bin = find_built_artifact(context, proj_dir, "ass-tx", kind="exe")
    tx_ui_bin = find_built_artifact(context, proj_dir, "ass-tx-ui", kind="exe")
    run_cmd(proj_dir, [tx_bin, "--version"])
    run_cmd(proj_dir, [tx_bin, "--self-test"])
    run_cmd(proj_dir, [tx_ui_bin, "--version"])
    ui_flags = ["--self-test"]
    if getattr(context.options, "without_gpu", False):
        ui_flags.append("--without-gpu")
    run_cmd(proj_dir, [tx_ui_bin, *ui_flags])


def do_install(context, proj, proj_dir: Path) -> None:
    if install_distro_project(context, proj, proj_dir):
        return
    inst_dir = get_project_install_dir(context, proj.name)
    for name in ("ass-tx", "ass-tx-ui"):
        bin_src = find_built_artifact(context, proj_dir, name, kind="exe")
        copy_file_to(bin_src, inst_dir)
    stage_sdl_runtime(context, inst_dir)
    stage_ffmpeg_runtime(context, inst_dir)
