/*
 * Integration point for projects/ADuCM3029_demo_cn0548/src/cn0548.c.
 *
 * Add the matching include:
 *   #include "apolo_cn0548_application.h"
 *
 * Replace the final iio_app_run(...) return with this conditional:
 */
#ifdef APOLO_CN0548_APOLO_VARIANT
    return apolo_cn0548_application_run(ad7799_device);
#else
    return iio_app_run(devices, NO_OS_ARRAY_SIZE(devices));
#endif
