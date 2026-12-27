/*
 * ASS TX - Companion Transmission Daemon (minimal end-to-end demonstrator)
 * This file is part of ASS.
 *
 * ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
 * General Public License as published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
 * General Public License for more details.
 *
 * You should have received a copy of the Affero GNU General Public License along with ASS.
 * If not, see <https://www.gnu.org/licenses/>
 *
 * Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.
 */

#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#include "ass/ass_sdk.h"
#include "version.h"

typedef unsigned (*av_version_fn)(void);

static bool probe_ffmpeg_lib(const char* base_dir, const char* const* candidates, const char* sym_name, unsigned* out_ver)
{
    char path[1024];
    char first_err[512] = {0};
    SDL_SharedObject* obj = NULL;

    for (size_t i = 0; candidates[i] != NULL && obj == NULL; i++) {
        if (base_dir && base_dir[0]) {
            SDL_snprintf(path, sizeof(path), "%s%s", base_dir, candidates[i]);
            obj = SDL_LoadObject(path);
            if (!obj && !first_err[0]) {
                SDL_strlcpy(first_err, SDL_GetError(), sizeof(first_err));
            }
        }
        if (!obj) {
            obj = SDL_LoadObject(candidates[i]);
            if (!obj && !first_err[0]) {
                SDL_strlcpy(first_err, SDL_GetError(), sizeof(first_err));
            }
        }
    }
    if (!obj) {
        fprintf(stderr, "[ass-tx] Failed to load %s (%s)\n", candidates[0], first_err[0] ? first_err : SDL_GetError());
        return false;
    }

    av_version_fn fn = (av_version_fn)SDL_LoadFunction(obj, sym_name);
    if (!fn) {
        fprintf(stderr, "[ass-tx] Missing symbol %s (%s)\n", sym_name, SDL_GetError());
        SDL_UnloadObject(obj);
        return false;
    }

    *out_ver = fn();
    SDL_UnloadObject(obj);
    return true;
}

static bool run_ffmpeg_probe(void)
{
    const char* base = SDL_GetBasePath();
#if defined(_WIN32)
    static const char* const avutil_names[]   = {"avutil-60.dll", "avutil-59.dll", "avutil.dll", NULL};
    static const char* const avcodec_names[]  = {"avcodec-62.dll", "avcodec-61.dll", "avcodec.dll", NULL};
    static const char* const avformat_names[] = {"avformat-62.dll", "avformat-61.dll", "avformat.dll", NULL};
#elif defined(__APPLE__)
    static const char* const avutil_names[]   = {"libavutil.dylib", "libavutil.60.dylib", "libavutil.59.dylib", NULL};
    static const char* const avcodec_names[]  = {"libavcodec.dylib", "libavcodec.62.dylib", "libavcodec.61.dylib", NULL};
    static const char* const avformat_names[] = {"libavformat.dylib", "libavformat.62.dylib", "libavformat.61.dylib", NULL};
#else
    static const char* const avutil_names[]   = {"libavutil.so", "libavutil.so.60", "libavutil.so.59", NULL};
    static const char* const avcodec_names[]  = {"libavcodec.so", "libavcodec.so.62", "libavcodec.so.61", NULL};
    static const char* const avformat_names[] = {"libavformat.so", "libavformat.so.62", "libavformat.so.61", NULL};
#endif

    unsigned vu = 0, vc = 0, vf = 0;
    if (!probe_ffmpeg_lib(base, avutil_names, "avutil_version", &vu) ||
        !probe_ffmpeg_lib(base, avcodec_names, "avcodec_version", &vc) ||
        !probe_ffmpeg_lib(base, avformat_names, "avformat_version", &vf)) {
        return false;
    }

    printf("ass-tx self-test OK (%s, avutil=%u.%u.%u, avcodec=%u.%u.%u, avformat=%u.%u.%u)\n",
           ASS_VERSION_STRING,
           (vu >> 16) & 0xffu, (vu >> 8) & 0xffu, vu & 0xffu,
           (vc >> 16) & 0xffu, (vc >> 8) & 0xffu, vc & 0xffu,
           (vf >> 16) & 0xffu, (vf >> 8) & 0xffu, vf & 0xffu);
    return true;
}

int main(int argc, char* argv[])
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--version") == 0) {
            printf("ass-tx %s (sdk abi %u)\n", ASS_VERSION_STRING, ASS_SDK_ABI_VERSION);
            return 0;
        }
        if (strcmp(argv[i], "--self-test") == 0) {
            return run_ffmpeg_probe() ? 0 : 1;
        }
    }
    printf("ass-tx %s ready\n", ASS_VERSION_STRING);
    return 0;
}
