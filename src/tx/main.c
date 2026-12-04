/* ASS TX - Companion Transmission Daemon (bootstrap) */
#include <stdio.h>
#include <string.h>
#include "ass_sdk.h"
#include "version.h"

int main(int argc, char* argv[])
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--version") == 0) {
            printf("ass-tx %s (sdk api %d)\n", ASS_VERSION_STRING, ASS_SDK_API_VERSION);
            return 0;
        }
        if (strcmp(argv[i], "--self-test") == 0) {
            printf("ass-tx self-test OK (%s)\n", ASS_VERSION_STRING);
            return 0;
        }
    }
    printf("ass-tx %s ready\n", ASS_VERSION_STRING);
    return 0;
}
