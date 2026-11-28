#ifndef APOLO_CN0548_APPLICATION_H
#define APOLO_CN0548_APPLICATION_H
#include "ad7799.h"
#ifdef __cplusplus
extern "C" {
#endif
/*
 * Application-specific entry point. The implementation must obtain the
 * existing UART/timer descriptors from the selected ADuCM3029 BSP variant,
 * disable the IIO UART transport, synchronize Unix time, attach the APOLO
 * callbacks, and run the application loop. No UART/timer settings are
 * prescribed here because the CN0548 demo does not currently expose them.
 */
int apolo_cn0548_application_run(struct ad7799_dev *initialized_adc);
#ifdef __cplusplus
}
#endif
#endif
