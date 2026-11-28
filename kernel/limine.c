/* limine.c - Limine boot protocol declarations for NEXUS OS.
 *
 * Only what the initial boot milestone requires is declared here:
 *   - the Limine base revision tag (we comply with base revision 6, the latest
 *     revision described by the Limine boot protocol specification), and
 *   - the request start/end delimiters so Limine scans only our request area.
 *
 * No optional feature requests (framebuffer, memory map, HHDM, ...) are added
 * yet; they are not needed to boot and would exceed the M0.3 scope.
 *
 * All objects are placed in the sections the linker script keeps and maps into
 * the dedicated writable `limine_requests` segment.
 */

#include <stdint.h>

#include "limine.h"

/* Base revision tag. The bootloader rewrites element [2] to 0 on success, or
 * to the revision it actually used if it could not comply. */
__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

/* Request delimiters (8-byte aligned, as required by the protocol). */
__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

/* Return 1 if the bootloader complied with our requested base revision,
 * 0 otherwise (per LIMINE_BASE_REVISION_SUPPORTED). */
int limine_base_revision_supported(void)
{
    return LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) ? 1 : 0;
}
