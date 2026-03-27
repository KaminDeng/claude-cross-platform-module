/* port/template/libname_port_impl.c
 *
 * Port implementation template — copy this file to port/<platform>/ and
 * implement each function.  Remove the #error directives as you go.
 *
 * Register this file in port/<platform>/CMakeLists.txt (see CMakeLists_port.txt).
 */

#include "libname_port.h"

/* Replace with platform-specific headers */
/* #include <time.h>          */  /* POSIX */
/* #include "FreeRTOS.h"      */  /* FreeRTOS */
/* #include "stm32f4xx_hal.h" */  /* STM32 HAL */

uint32_t libname_port_time_ms(void) {
#error "Implement: return monotonic time in milliseconds"
}

void libname_port_log(const char *buf, size_t len) {
#error "Implement: write len bytes from buf to debug output"
    (void)buf;
    (void)len;
}

void *libname_port_malloc(size_t size) {
#error "Implement: allocate size bytes (use pvPortMalloc / malloc / tlsf)"
    (void)size;
    return 0;
}

void libname_port_free(void *ptr) {
#error "Implement: free ptr (use vPortFree / free / tlsf_free)"
    (void)ptr;
}

void libname_port_assert_fail(const char *expr, const char *file, int line) {
#error "Implement: log failure and halt (abort / __BKPT / Error_Handler)"
    (void)expr;
    (void)file;
    (void)line;
    while (1) {}
}
