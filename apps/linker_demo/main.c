/**
 * @file main.c
 * @brief Linux-style linker data structures demonstration
 *
 * This demo shows how to work with linker sections, symbols,
 * and memory layout in a Linux kernel-style approach.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <link.h>
#include <elf.h>

#include "core.h"
#include "utils.h"
#include "logger.h"
#include "linker_sections.h"

/* ============================================================
 * 1. SECTION PLACEMENT DEMO
 * Place variables in specific sections using attributes
 * ============================================================ */

/* Variable in .data section (initialized, read-write) */
static int data_var __section(".data") = 0x12345678;

/* Variable in .rodata section (read-only) */
static const char rodata_str[] __section(".rodata") = "Read-only string";

/* Variable in .bss section (uninitialized, zeroed) */
static char bss_buffer[256] __section(".bss");

/* Page-aligned data */
static int page_aligned_data __page_aligned __section(".data") = 0xDEADBEEF;

/* ============================================================
 * 2. CUSTOM SECTION REGISTRATION DEMO
 * Register structures in custom sections for iteration
 * ============================================================ */

/* Declare linker symbols for our custom sections */
DECLARE_SECTION(void, drivers);
DECLARE_SECTION(void, commands);

/* Example driver structure */
struct driver {
    const char *name;
    int (*probe)(void);
    void (*remove)(void);
};

static int dummy_probe(void) { printf("  [driver] probed\n"); return 0; }
static void dummy_remove(void) { printf("  [driver] removed\n"); }

/* Register drivers in custom section */
static struct driver driver_uart = {
    .name = "uart",
    .probe = dummy_probe,
    .remove = dummy_remove,
};
REGISTER_DRIVER(driver_uart);

static struct driver driver_spi = {
    .name = "spi",
    .probe = dummy_probe,
    .remove = dummy_remove,
};
REGISTER_DRIVER(driver_spi);

static struct driver driver_i2c = {
    .name = "i2c",
    .probe = dummy_probe,
    .remove = dummy_remove,
};
REGISTER_DRIVER(driver_i2c);

/* Register commands in custom section */
static int cmd_hello(int argc, char *argv[]) {
    (void)argc; (void)argv;
    printf("  Hello from linker demo!\n");
    return 0;
}

static int cmd_info(int argc, char *argv[]) {
    (void)argc; (void)argv;
    printf("  Linker data structure demo v1.0\n");
    return 0;
}

static struct command cmd_hello_entry = {
    .name = "hello",
    .description = "Print hello message",
    .handler = cmd_hello,
};
REGISTER_COMMAND(cmd_hello_entry);

static struct command cmd_info_entry = {
    .name = "info",
    .description = "Show demo info",
    .handler = cmd_info,
};
REGISTER_COMMAND(cmd_info_entry);

/* ============================================================
 * 3. CONSTRUCTOR/DESTRUCTOR DEMO
 * Functions that run before main() and after exit()
 * ============================================================ */

static int init_counter = 0;

static void __init early_init(void) {
    init_counter++;
    printf("[constructor] early_init() called (init_counter=%d)\n", init_counter);
}

static void __init another_init(void) {
    init_counter++;
    printf("[constructor] another_init() called (init_counter=%d)\n", init_counter);
}

static void __exit cleanup(void) {
    printf("[destructor] cleanup() called\n");
}

/* ============================================================
 * 4. WEAK SYMBOL DEMO
 * Weak symbols can be overridden by strong definitions
 * ============================================================ */

/* Weak function - can be overridden by strong definition in another
 * translation unit or library. If no strong definition exists, this
 * weak version is used. This is common in HAL/SDK code. */
int __weak board_init(void) {
    printf("  [weak] Default board_init (could be overridden by user)\n");
    return 0;
}

/* Note: To demonstrate override, create board_init_override.c with:
 *   int board_init(void) {
 *       printf("  [strong] Custom board_init (overrides weak)\n");
 *       return 0;
 *   }
 * Then link it with this program. The strong version wins.
 */

/* ============================================================
 * 5. NOINLINE AND ALWAYS_INLINE DEMO
 * Control function inlining behavior
 * ============================================================ */

static int __noinline noinline_function(int x) {
    return x * 2;
}

static __attribute__((always_inline)) inline int always_inline_function(int x) {
    return x + 1;
}

/* ============================================================
 * 6. LINKER MAP INFO DEMO
 * Print information about ELF sections
 * ============================================================ */

/* Standard ELF section symbols provided by linker */
extern char __executable_start[];
extern char __etext[];
extern char _etext[];
extern char __data_start[];
extern char _edata[];
extern char __bss_start[];
extern char _end[];

static void print_standard_sections(void) {
    printf("\n=== Standard ELF Sections (Linux-style) ===\n");
    printf("  .text region:  %p - %p (size: %lu bytes)\n",
           (void *)__executable_start, (void *)__etext,
           (unsigned long)(__etext - __executable_start));
    printf("  .data region:  %p - %p (size: %lu bytes)\n",
           (void *)__data_start, (void *)_edata,
           (unsigned long)(_edata - __data_start));
    printf("  .bss region:   %p - %p (size: %lu bytes)\n",
           (void *)__bss_start, (void *)_end,
           (unsigned long)(_end - __bss_start));
    printf("  Program end:   %p\n", (void *)_end);
}

static void print_custom_sections(void) {
    printf("\n=== Custom Linker Sections ===\n");

    /* Print driver section info */
    if ((void *)&__start_drivers < (void *)&__stop_drivers) {
        printf("  'drivers' section: %p - %p (%zu entries, %zu bytes)\n",
               (void *)&__start_drivers, (void *)&__stop_drivers,
               SECTION_COUNT(struct driver, drivers),
               SECTION_SIZE(drivers));
    } else {
        printf("  'drivers' section: empty\n");
    }

    /* Print command section info */
    if ((void *)&__start_commands < (void *)&__stop_commands) {
        printf("  'commands' section: %p - %p (%zu entries, %zu bytes)\n",
               (void *)&__start_commands, (void *)&__stop_commands,
               SECTION_COUNT(struct command, commands),
               SECTION_SIZE(commands));
    } else {
        printf("  'commands' section: empty\n");
    }
}

/* ============================================================
 * 7. SECTION ITERATION DEMO
 * Iterate through registered structures
 * ============================================================ */

static void iterate_drivers(void) {
    printf("\n=== Iterating Registered Drivers ===\n");
    int count = 0;

    FOR_EACH_IN_SECTION(struct driver, drivers, drv) {
        printf("  [%d] driver '%s' at %p\n", count++, drv->name, (void *)drv);
        if (drv->probe) {
            drv->probe();
        }
    }

    if (count == 0) {
        printf("  No drivers registered\n");
    }
}

static void iterate_commands(void) {
    printf("\n=== Iterating Registered Commands ===\n");
    int count = 0;

    FOR_EACH_IN_SECTION(struct command, commands, cmd) {
        printf("  [%d] %-10s - %s\n", count++, cmd->name, cmd->description);
    }

    if (count == 0) {
        printf("  No commands registered\n");
    }
}

/* Execute a command by name */
static int execute_command(const char *name, int argc, char *argv[]) {
    FOR_EACH_IN_SECTION(struct command, commands, cmd) {
        if (strcmp(cmd->name, name) == 0 && cmd->handler) {
            return cmd->handler(argc, argv);
        }
    }
    printf("  Command '%s' not found\n", name);
    return -1;
}

/* ============================================================
 * 8. DL_ITERATE_PHDR DEMO
 * Walk through program headers at runtime
 * ============================================================ */

static int callback(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    (void)data;

    printf("  %s\n", info->dlpi_name[0] ? info->dlpi_name : "(main program)");
    printf("    Base address: %p\n", (void *)info->dlpi_addr);
    printf("    Number of segments: %d\n", info->dlpi_phnum);

    for (int i = 0; i < info->dlpi_phnum; i++) {
        const char *type;
        switch (info->dlpi_phdr[i].p_type) {
            case PT_NULL:    type = "NULL"; break;
            case PT_LOAD:    type = "LOAD"; break;
            case PT_DYNAMIC: type = "DYNAMIC"; break;
            case PT_INTERP:  type = "INTERP"; break;
            case PT_NOTE:    type = "NOTE"; break;
            case PT_PHDR:    type = "PHDR"; break;
            case PT_GNU_EH_FRAME: type = "GNU_EH_FRAME"; break;
            case PT_GNU_STACK: type = "GNU_STACK"; break;
            case PT_GNU_RELRO: type = "GNU_RELRO"; break;
            default:         type = "UNKNOWN"; break;
        }
        printf("    [%d] %-15s offset=0x%lx vaddr=0x%lx flags=%c%c%c\n",
               i, type,
               (unsigned long)info->dlpi_phdr[i].p_offset,
               (unsigned long)info->dlpi_phdr[i].p_vaddr,
               (info->dlpi_phdr[i].p_flags & PF_R) ? 'R' : '-',
               (info->dlpi_phdr[i].p_flags & PF_W) ? 'W' : '-',
               (info->dlpi_phdr[i].p_flags & PF_X) ? 'X' : '-');
    }
    return 0;
}

static void print_program_headers(void) {
    printf("\n=== Program Headers (via dl_iterate_phdr) ===\n");
    dl_iterate_phdr(callback, NULL);
}

/* ============================================================
 * 9. SYMBOL INSPECTION DEMO
 * Use dladdr to get symbol information
 * ============================================================ */

static void print_symbol_info(void *addr, const char *label) {
    Dl_info info;
    if (dladdr(addr, &info)) {
        printf("  %s:\n", label);
        printf("    Address:    %p\n", addr);
        printf("    Symbol:     %s\n", info.dli_sname ? info.dli_sname : "(unknown)");
        printf("    File:       %s\n", info.dli_fname ? info.dli_fname : "(unknown)");
        printf("    Base:       %p\n", info.dli_fbase);
    }
}

/* ============================================================
 * MAIN
 * ============================================================ */

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    /* Initialize logger */
    logger_init(LOG_LEVEL_INFO);

    LOGI("linker_demo", "=== Linux-Style Linker Data Structure Demo ===");

    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║     Linux-Style Linker Data Structures Demonstration         ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");

    /* Demo 1: Show that constructors ran before main */
    printf("\n=== 1. Constructor/Destructor Demo ===\n");
    printf("  Constructors called before main: %d\n", init_counter);

    /* Demo 2: Weak symbol override */
    printf("\n=== 2. Weak Symbol Override Demo ===\n");
    board_init();

    /* Demo 3: Standard ELF sections */
    print_standard_sections();

    /* Demo 4: Custom sections */
    print_custom_sections();

    /* Demo 5: Iterate drivers */
    iterate_drivers();

    /* Demo 6: Iterate commands */
    iterate_commands();

    /* Demo 7: Execute command from section */
    printf("\n=== 3. Executing Commands from Section ===\n");
    execute_command("hello", 0, NULL);
    execute_command("info", 0, NULL);
    execute_command("nonexistent", 0, NULL);

    /* Demo 8: Inline control */
    printf("\n=== 4. Inline Control Demo ===\n");
    printf("  noinline_function(21) = %d\n", noinline_function(21));
    printf("  always_inline_function(41) = %d\n", always_inline_function(41));

    /* Demo 9: Section-placed variables */
    printf("\n=== 5. Section-Placed Variables ===\n");
    printf("  data_var @ %p = 0x%08X\n", (void *)&data_var, data_var);
    printf("  page_aligned_data @ %p = 0x%08X\n",
           (void *)&page_aligned_data, page_aligned_data);
    printf("  rodata_str @ %p = \"%s\"\n", (void *)rodata_str, rodata_str);
    printf("  bss_buffer @ %p (first byte = 0x%02X)\n",
           (void *)bss_buffer, (unsigned char)bss_buffer[0]);

    /* Demo 10: Program headers */
    print_program_headers();

    /* Demo 11: Symbol info */
    printf("\n=== Symbol Information (via dladdr) ===\n");
    print_symbol_info((void *)(uintptr_t)main, "main()");
    print_symbol_info((void *)(uintptr_t)printf, "printf()");
    print_symbol_info((void *)(uintptr_t)board_init, "board_init()");

    printf("\n");
    LOGI("linker_demo", "Demo completed successfully");
    printf("\nNote: Destructor will run after main() returns.\n");

    return 0;
}
