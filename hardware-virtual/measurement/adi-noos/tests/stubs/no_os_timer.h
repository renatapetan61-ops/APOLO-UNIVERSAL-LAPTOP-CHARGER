#ifndef APOLO_TEST_STUB_NO_OS_TIMER_H
#define APOLO_TEST_STUB_NO_OS_TIMER_H
#include <stdint.h>
struct no_os_timer_desc { int unused; };
int32_t no_os_timer_get_elapsed_time_nsec(struct no_os_timer_desc *desc,
                                           uint64_t *elapsed_time);
#endif
