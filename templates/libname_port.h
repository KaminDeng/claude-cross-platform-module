/** @file   libname_port.h
 *  @brief  Platform port interface for libname.
 *
 *  This file declares the interface that every port implementation MUST provide.
 *  It is a pure declaration — no implementation code here.
 *
 *  Port implementations live in port/<platform>/libname_port_impl.c and are
 *  compiled into a CMake STATIC target named `libname_port_impl`.
 *  The core library links against it via:
 *    target_link_libraries(libname PRIVATE libname_port_impl)
 *
 *  To add a new port:
 *    1. Copy port/template/libname_port_impl.c to port/<platform>/
 *    2. Implement all functions (remove the #error lines)
 *    3. Add a CMakeLists.txt in port/<platform>/ (see CMakeLists_port.txt template)
 */

#ifndef LIBNAME_PORT_H_
#define LIBNAME_PORT_H_

#include <stddef.h>   /* size_t */
#include <stdint.h>   /* uint32_t */

#ifdef __cplusplus
extern "C" {
#endif

/* ── Time ─────────────────────────────────────────────────────────────── */

/** @brief  Return monotonic time in milliseconds.
 *  @return Milliseconds since an arbitrary epoch (wraps at UINT32_MAX). */
uint32_t libname_port_time_ms(void);

/* ── Logging / Debug output ───────────────────────────────────────────── */

/** @brief  Write @p len bytes from @p buf to the debug output channel.
 *  @param  buf  Data to write (not necessarily NUL-terminated).
 *  @param  len  Number of bytes to write. */
void libname_port_log(const char *buf, size_t len);

/* ── Memory allocation ────────────────────────────────────────────────── */

/** @brief  Allocate @p size bytes.  Behaviour on failure is port-defined. */
void *libname_port_malloc(size_t size);

/** @brief  Free a pointer previously returned by libname_port_malloc(). */
void libname_port_free(void *ptr);

/* ── Assertion / Panic ────────────────────────────────────────────────── */

/** @brief  Called when an internal assertion fails.  Must not return.
 *  @param  expr  Stringified assertion expression.
 *  @param  file  Source file name (use LIBNAME_FILENAME macro).
 *  @param  line  Source line number. */
void libname_port_assert_fail(const char *expr, const char *file, int line);

/* ── Convenience macro ────────────────────────────────────────────────── */
#include "libname_compat.h"
#define LIBNAME_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            libname_port_assert_fail(#cond, LIBNAME_FILENAME, __LINE__); \
        } \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* LIBNAME_PORT_H_ */
