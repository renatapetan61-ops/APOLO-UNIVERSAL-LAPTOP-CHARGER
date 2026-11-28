#ifndef APOLO_TEST_STUB_AD7799_H
#define APOLO_TEST_STUB_AD7799_H
#include <stdint.h>
#include <stdbool.h>
#define ID_AD7798 0x8
#define ID_AD7799 0x9
#define AD7799_ID_MASK 0x0F
#define AD7799_REG_ID 0x4
#define AD7799_CH_AIN1P_AIN1M 0
#define AD7799_CH_AIN2P_AIN2M 1
#define AD7799_CH_AIN3P_AIN3M 2
#define AD7799_REG_STAT 0
#define AD7799_STAT_ERR 0x40
enum ad7799_precision { AD7799_PRECISION_MV, AD7799_PRECISION_UV };
struct ad7799_dev { uint8_t chip_type; enum ad7799_precision precision; };
int32_t ad7799_read_channel(struct ad7799_dev *, uint8_t, int32_t *);
int32_t ad7799_read(struct ad7799_dev *, uint8_t, uint32_t *);
#endif
