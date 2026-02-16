/**
 * @file core.c
 * @brief Core component implementation
 */

#include "core.h"
#include <stdio.h>
#include <string.h>

#define CORE_VERSION "1.0.0"

static int g_core_initialized = 0;

int core_init(void)
{
    if (g_core_initialized) {
        printf("[core] already initialized\n");
        return 0;
    }

    printf("[core] initializing...\n");
    g_core_initialized = 1;

    return 0;
}

int core_process(const void *data, int len)
{
    if (!g_core_initialized) {
        fprintf(stderr, "[core] not initialized\n");
        return -1;
    }

    if (!data || len <= 0) {
        fprintf(stderr, "[core] invalid parameters\n");
        return -1;
    }

#ifdef CORE_DEBUG_MODE
    printf("[core] processing %d bytes: ", len);
    const unsigned char *p = (const unsigned char *)data;
    for (int i = 0; i < len && i < 16; i++) {
        printf("%02x ", p[i]);
    }
    printf("...\n");
#endif

    return 0;
}

const char *core_get_version(void)
{
    return CORE_VERSION;
}
