#include <stdio.h>
#include <string.h>

#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

#define BUILD "build/"
#define RAYLIB_PATH "thirdparty/raylib/raylib-6.0_linux_amd64/"

int main(int argc, char **argv) {
    GO_REBUILD_URSELF(argc, argv);
    int result = 1;
    Cmd cmd = {0};

    if (!mkdir_if_not_exists(BUILD)) return_defer(1);

    assert(argc >= 1 && "Not sure how this program is getting executed, ideally argc should be atleast 1!");
    const char *program = shift(argv, argc);

#define USAGE                                                   \
    do {                                                        \
        nob_log(INFO, "Usage: %s [SUBCOMMAND]", program);       \
        nob_log(INFO, "SUBCOMMAND(s):");                        \
        nob_log(INFO, "  debug: Create build with debug mode"); \
        nob_log(INFO, "  help : Print this help message");      \
    } while(0)

    bool debug = false;
    if (argc > 0) {
        const char *subcommand = shift(argv, argc);
        if (strcmp(subcommand, "help") == 0) {
            USAGE;
            return_defer(0);
        } else if (strcmp(subcommand, "debug") == 0) {
            debug = true;
        } else {
            nob_log(ERROR, "Invalid subcommand: `%s`", subcommand);
            USAGE;
            return_defer(1);
        }
    }

    cmd_append(&cmd, "cc");

    // Warning flags
    cmd_append(&cmd, "-Wall", "-Wextra", "-Werror");
    cmd_append(&cmd, "-Wno-unused-result");

    // #define (s)
    cmd_append(&cmd, "-D_GNU_SOURCE");

    if (debug) {
        cmd_append(&cmd, "-DDEBUG");
        cmd_append(&cmd, "-ggdb");
        cmd_append(&cmd, "-O0");
        cmd_append(&cmd, "-Wl,--no-as-needed");
        cmd_append(&cmd, "-Wl,--undefined=main");
    } else {
        cmd_append(&cmd, "-s");
        cmd_append(&cmd, "-O3");
    }
    
    // Output
    cmd_append(&cmd, "-o", BUILD"main");

    // Source
    cmd_append(&cmd, "src/main.c");

    // Includes
    cmd_append(&cmd, "-I", "thirdparty/");
    cmd_append(&cmd, "-I", RAYLIB_PATH"include");

    // Static Libs
    cmd_append(&cmd, RAYLIB_PATH"lib/libraylib.a");
    cmd_append(&cmd, "-Wl,-Bstatic", "-lX11", "-lxcb", "-lXau", "-lXdmcp");

    // Dynamic Libs
    cmd_append(&cmd, "-Wl,-Bdynamic", "-lm", "-lpthread", "-ldl");

    if (!cmd_run(&cmd)) return_defer(1);

    result = 0;
defer:
    free(cmd.items);
    return result;
}

