/*
 * Integration point for projects/ADuCM3029_demo_cn0548/src/cn0548.c.
 *
 * Add the matching include:
 *   #include "apolo_cn0548_application.h"
 *
 * Replace the final iio_app_run(...) return with this conditional.
 * Both macros are required for the non-IIO APOLO build.
 */
#ifdef APOLO_CN0548_APOLO_VARIANT
#ifndef APOLO_CN0548_DISABLE_IIO
#error "Define APOLO_CN0548_DISABLE_IIO for the APOLO application variant"
#endif
    return apolo_cn0548_application_run(ad7799_device);
#else
#ifdef APOLO_CN0548_DISABLE_IIO
#error "APOLO_CN0548_DISABLE_IIO requires APOLO_CN0548_APOLO_VARIANT"
#endif
    return iio_app_run(devices, NO_OS_ARRAY_SIZE(devices));
#endif
