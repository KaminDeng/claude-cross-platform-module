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
#error "Implement libname_port_time_ms: POSIX=clock_gettime(CLOCK_MONOTONIC) | FreeRTOS=xTaskGetTickCount() | bare-metal=HAL_GetTick() or SysTick"
}

void libname_port_log(const char *buf, size_t len) {
#error "Implement libname_port_log: POSIX=write(STDERR_FILENO,...) | FreeRTOS=SEGGER_RTT_Write() | bare-metal=UART_Transmit()"
    (void)buf;
    (void)len;
}

void *libname_port_malloc(size_t size) {
#error "Implement libname_port_malloc: POSIX=malloc() | FreeRTOS=pvPortMalloc() | bare-metal=tlsf_malloc() or static pool"
    (void)size;
    return 0;
}

void libname_port_free(void *ptr) {
#error "Implement libname_port_free: POSIX=free() | FreeRTOS=vPortFree() | bare-metal=tlsf_free() or no-op"
    (void)ptr;
}

void libname_port_assert_fail(const char *expr, const char *file, int line) {
#error "Implement libname_port_assert_fail: POSIX=fprintf(stderr,...)+abort() | FreeRTOS=taskDISABLE_INTERRUPTS()+for(;;) | bare-metal=__BKPT(0) or Error_Handler()"
    (void)expr;
    (void)file;
    (void)line;
    while (1) {}
}
