#ifndef APOLO_CN0548_APPLICATION_H
#define APOLO_CN0548_APPLICATION_H
#include "ad7799.h"
#ifdef __cplusplus
extern "C" {
#endif
/*
 * APOLO non-IIO entry point. The implementation requests existing UART and
 * timer descriptors plus a verified calibration/channel manifest from the
 * BSP provider. It emits one measurement frame and returns; no scheduler,
 * delay primitive, UART, timer, or analog configuration is invented here.
 */
int apolo_cn0548_application_run(struct ad7799_dev *initialized_adc);
#ifdef __cplusplus
}
#endif
#endif
