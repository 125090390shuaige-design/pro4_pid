#ifndef ZDT_CAN_H
#define ZDT_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "stm32f4xx_hal.h"

typedef enum {
    ZDT_CAN_OK = 0,
    ZDT_CAN_ERROR,
    ZDT_CAN_INVALID_ARG,
    ZDT_CAN_BUSY,
    ZDT_CAN_TIMEOUT
} ZdtCan_Status;

typedef enum {
    ZDT_CAN_DIR_CW = 0,
    ZDT_CAN_DIR_CCW = 1
} ZdtCan_Direction;

ZdtCan_Status ZdtCan_Init(CAN_HandleTypeDef *hcan);
ZdtCan_Status ZdtCan_Enable(CAN_HandleTypeDef *hcan, uint8_t addr, uint8_t enable);
ZdtCan_Status ZdtCan_SetSpeed(CAN_HandleTypeDef *hcan,
                              uint8_t addr,
                              ZdtCan_Direction dir,
                              uint16_t speed_rpm,
                              uint8_t accel);
ZdtCan_Status ZdtCan_Stop(CAN_HandleTypeDef *hcan, uint8_t addr);

#ifdef __cplusplus
}
#endif

#endif
