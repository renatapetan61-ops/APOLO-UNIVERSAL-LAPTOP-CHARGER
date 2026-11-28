#ifndef APOLO_TEST_STUB_NO_OS_UART_H
#define APOLO_TEST_STUB_NO_OS_UART_H
#include <stdint.h>
struct no_os_uart_desc { int unused; };
uint32_t no_os_uart_get_errors(struct no_os_uart_desc *desc);
int32_t no_os_uart_write(struct no_os_uart_desc *desc, const uint8_t *data,
                         uint32_t bytes_number);
#endif
