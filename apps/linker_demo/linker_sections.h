/**
 * @file linker_sections.h
 * @brief Linux-style linker section utilities and macros
 *
 * This header provides macros and utilities for working with
 * ELF linker sections, similar to Linux kernel patterns.
 */

#ifndef LINKER_SECTIONS_H
#define LINKER_SECTIONS_H

#include <stdint.h>
#include <stddef.h>

/*
 * Section Attribute Macros (Linux kernel style)
 * These place variables/functions in specific ELF sections
 */

/** Place variable in custom section */
#define __section(S) __attribute__((section(S)))

/** Align variable to boundary */
#define __aligned(X) __attribute__((aligned(X)))

/** Cache line alignment (typical 64 bytes) */
#define __cacheline_aligned __aligned(64)

/** Page alignment (4KB) */
#define __page_aligned __aligned(4096)

/** Mark symbol as weak */
#define __weak __attribute__((weak))

/** Mark function as constructor (runs before main) */
#define __init __attribute__((constructor))

/** Mark function as destructor (runs after main) */
#define __exit __attribute__((destructor))

/** Prevent optimization */
#define __used __attribute__((used))

/** Mark as noinline */
#define __noinline __attribute__((noinline))

/* Note: __always_inline is already defined by system headers */

/*
 * Linker-generated symbols
 * GNU ld automatically creates __start_<section> and __stop_<section>
 * symbols for sections with names that are valid C identifiers.
 * Use these to iterate over all items in a section.
 */

/** Declare external linker symbols for section bounds (use char[] type) */
#define DECLARE_SECTION(type, name) \
    extern char __start_##name[]; \
    extern char __stop_##name[]

/** Get pointer to start of section */
#define SECTION_START(type, name) ((type *)__start_##name)

/** Get pointer to end of section */
#define SECTION_STOP(type, name) ((type *)__stop_##name)

/** Get section size in bytes */
#define SECTION_SIZE(name) ((size_t)(__stop_##name - __start_##name))

/** Get pointer count in section */
#define SECTION_COUNT(type, name) \
    ((size_t)((__stop_##name - __start_##name) / sizeof(void *)))

/** Iterate over pointer items stored in a section */
#define FOR_EACH_PTR_IN_SECTION(type, name, var) \
    for (type **_pp = (type **)__start_##name, *var = _pp < (type **)__stop_##name ? *_pp : NULL; \
         _pp < (type **)__stop_##name; \
         var = *(++_pp))

/** Legacy macro - deprecated, use FOR_EACH_PTR_IN_SECTION */
#define FOR_EACH_IN_SECTION(type, name, var) FOR_EACH_PTR_IN_SECTION(type, name, var)

/*
 * Common Section Names (Linux conventions)
 */

#define SECTION_TEXT      ".text"
#define SECTION_RODATA    ".rodata"
#define SECTION_DATA      ".data"
#define SECTION_BSS       ".bss"
#define SECTION_INIT      ".init_array"
#define SECTION_FINI      ".fini_array"

/** Custom sections for driver-like registration */
#define SECTION_DRIVERS   "drivers"
#define SECTION_DEVICES   "devices"
#define SECTION_COMMANDS  "commands"
#define SECTION_HOOKS     "hooks"

/*
 * Registration Macros
 * These allow automatic registration of structures at compile time,
 * similar to Linux kernel module_init/module_exit patterns.
 */

/**
 * Register a driver structure
 * Usage: REGISTER_DRIVER(my_driver)
 */
#define REGISTER_DRIVER(drv) \
    static const void *__drv_##drv __used __section(SECTION_DRIVERS) = &drv

/**
 * Register a command handler
 * Usage: REGISTER_COMMAND(my_cmd)
 */
#define REGISTER_COMMAND(cmd) \
    static const void *__cmd_##cmd __used __section(SECTION_COMMANDS) = &cmd

/*
 * Memory region structure for inspecting segments
 */
struct mem_region {
    const char *name;
    void *start;
    void *end;
    size_t size;
    unsigned int flags;
};

#define MEM_REGION_FLAG_READ    (1 << 0)
#define MEM_REGION_FLAG_WRITE   (1 << 1)
#define MEM_REGION_FLAG_EXEC    (1 << 2)

/*
 * Section information structure
 */
struct section_info {
    const char *name;
    void *addr;
    size_t size;
};

/*
 * Function pointer types for init/exit callbacks
 */
typedef int (*init_fn_t)(void);
typedef void (*exit_fn_t)(void);

/*
 * Command structure example for section-based command registration
 */
struct command {
    const char *name;
    const char *description;
    int (*handler)(int argc, char *argv[]);
};

/**
 * Helper to get section info
 */
static inline void get_section_info(const char *name, void *start, void *end,
                                   struct section_info *info)
{
    info->name = name;
    info->addr = start;
    info->size = (size_t)end - (size_t)start;
}

#endif /* LINKER_SECTIONS_H */
