#include "apolo_cn0548_bridge.h"
#include <stdio.h>
static int safe_id(const char *s){
 size_t n=0;if(!s||!*s)return 0;
 for(;*s;s++,n++){char c=*s;if(n>=48)return 0;
  if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'))return 0;}
 return 1;
}
int apolo_cn0548_bridge_emit(apolo_adicup3029_ops *ops,apolo_bridge_state *state){
 int32_t v=0,i=0;bool vo=false,io=false;char line[512];int n;uint64_t ms;const char *p;
 if(!ops||!state||!ops->read_calibrated||!ops->self_test||!ops->uart_write||!ops->unix_time_ms||
    !safe_id(ops->instrument_id)||!safe_id(ops->calibration_id))return -1;
 if(ops->self_test(ops->ctx)!=0)return -2;
 if(ops->read_calibrated(ops->ctx,APOLO_CH_VOLTAGE,&v,&vo)!=0||
    ops->read_calibrated(ops->ctx,APOLO_CH_CURRENT,&i,&io)!=0)return -3;
 if(vo||io)return -4;
 p=v>100?"CENTER_POSITIVE":(v< -100?"CENTER_NEGATIVE":"UNKNOWN");
 ms=ops->unix_time_ms(ops->ctx);
 n=snprintf(line,sizeof(line),
  "{\"protocol\":\"apolo-electrical-meter/1\",\"data_origin\":\"PHYSICAL_INSTRUMENT\","
  "\"instrument_id\":\"%.48s\",\"calibration_id\":\"%.48s\",\"sequence\":%u,"
  "\"timestamp_unix\":%.3f,\"voltage_v\":%.3f,\"current_a\":%.3f,"
  "\"polarity\":\"%s\",\"connector_fit\":\"NOT_ASSESSED\","
  "\"self_test\":true,\"overrange\":false}\n",
  ops->instrument_id,ops->calibration_id,++state->sequence,(double)ms/1000.0,
  (double)v/1000.0,(double)i/1000.0,p);
 if(n<0||(size_t)n>=sizeof(line))return -5;
 return ops->uart_write(ops->ctx,line,(size_t)n);
}
