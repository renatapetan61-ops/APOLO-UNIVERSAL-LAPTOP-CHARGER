#ifndef APOLO_CN0548_BRIDGE_H
#define APOLO_CN0548_BRIDGE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { APOLO_CH_VOLTAGE=0, APOLO_CH_CURRENT=1 } apolo_channel;
typedef struct {
 int (*read_calibrated)(void*,apolo_channel,int32_t*,bool*);
 int (*self_test)(void*);
 int (*uart_write)(void*,const char*,size_t);
 uint64_t (*unix_time_ms)(void*);
 void *ctx; const char *instrument_id; const char *calibration_id;
} apolo_adicup3029_ops;
typedef struct { uint32_t sequence; } apolo_bridge_state;
/* Bind callbacks to the official ADuCM3029 BSP and AD779x driver. */
int apolo_cn0548_bridge_emit(apolo_adicup3029_ops*,apolo_bridge_state*);
#ifdef __cplusplus
}
#endif
#endif
