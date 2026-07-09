#include "modules/zdt_can.h"

#include <string.h>
#include "cmsis_os2.h"

#define ZDT_CAN_CHECKSUM 0x6BU
#define ZDT_CMD_ENABLE 0xF3U
#define ZDT_CMD_SPEED  0xF6U
#define ZDT_CMD_STOP   0xFEU
#define ZDT_KEY_ENABLE 0xABU
#define ZDT_KEY_STOP   0x98U
#define ZDT_CAN_TX_TIMEOUT_MS 10U

static osMutexId_t s_zdt_can_mutex;

static uint32_t ZdtCan_MakeExtId(uint8_t addr)
{
    return ((uint32_t)addr) << 8;
}

static ZdtCan_Status ZdtCan_SendExt(CAN_HandleTypeDef *hcan,
                                    uint32_t ext_id,
                                    const uint8_t *data,
                                    uint8_t len)
{
    CAN_TxHeaderTypeDef header;
    uint32_t mailbox;
    uint32_t waited_ms = 0U;

    if ((hcan == NULL) || (data == NULL) || (len == 0U) || (len > 8U)) {
        return ZDT_CAN_INVALID_ARG;
    }

    if (osMutexAcquire(s_zdt_can_mutex, ZDT_CAN_TX_TIMEOUT_MS) != osOK) {
        return ZDT_CAN_TIMEOUT;
    }

    while (HAL_CAN_GetTxMailboxesFreeLevel(hcan) == 0U) {
        if (waited_ms >= ZDT_CAN_TX_TIMEOUT_MS) {
            osMutexRelease(s_zdt_can_mutex);
            return ZDT_CAN_BUSY;
        }
        osDelay(1);
        waited_ms++;
    }

    memset(&header, 0, sizeof(header));
    header.IDE = CAN_ID_EXT;
    header.ExtId = ext_id;
    header.RTR = CAN_RTR_DATA;
    header.DLC = len;
    header.TransmitGlobalTime = DISABLE;

    if (HAL_CAN_AddTxMessage(hcan, &header, (uint8_t *)data, &mailbox) != HAL_OK) {
        osMutexRelease(s_zdt_can_mutex);
        return ZDT_CAN_ERROR;
    }

    osMutexRelease(s_zdt_can_mutex);
    return ZDT_CAN_OK;
}

ZdtCan_Status ZdtCan_Init(CAN_HandleTypeDef *hcan)
{
    CAN_FilterTypeDef filter;

    if (hcan == NULL) {
        return ZDT_CAN_INVALID_ARG;
    }

    if (s_zdt_can_mutex == NULL) {
        s_zdt_can_mutex = osMutexNew(NULL);
        if (s_zdt_can_mutex == NULL) {
            return ZDT_CAN_ERROR;
        }
    }

    memset(&filter, 0, sizeof(filter));
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0;
    filter.FilterActivation = ENABLE;
    filter.SlaveStartFilterBank = 14;

    if (HAL_CAN_ConfigFilter(hcan, &filter) != HAL_OK) {
        return ZDT_CAN_ERROR;
    }

    return (HAL_CAN_Start(hcan) == HAL_OK) ? ZDT_CAN_OK : ZDT_CAN_ERROR;
}

ZdtCan_Status ZdtCan_Enable(CAN_HandleTypeDef *hcan, uint8_t addr, uint8_t enable)
{
    uint8_t cmd[5] = {ZDT_CMD_ENABLE, ZDT_KEY_ENABLE, (enable != 0U), 0U, ZDT_CAN_CHECKSUM};
    return ZdtCan_SendExt(hcan, ZdtCan_MakeExtId(addr), cmd, sizeof(cmd));
}

ZdtCan_Status ZdtCan_SetSpeed(CAN_HandleTypeDef *hcan,
                              uint8_t addr,
                              ZdtCan_Direction dir,
                              uint16_t speed_rpm,
                              uint8_t accel)
{
    uint8_t cmd[7] = {
        ZDT_CMD_SPEED,
        (uint8_t)dir,
        (uint8_t)(speed_rpm >> 8),
        (uint8_t)(speed_rpm & 0xFFU),
        accel,
        0U,
        ZDT_CAN_CHECKSUM,
    };
    return ZdtCan_SendExt(hcan, ZdtCan_MakeExtId(addr), cmd, sizeof(cmd));
}

ZdtCan_Status ZdtCan_Stop(CAN_HandleTypeDef *hcan, uint8_t addr)
{
    uint8_t cmd[4] = {ZDT_CMD_STOP, ZDT_KEY_STOP, 0U, ZDT_CAN_CHECKSUM};
    return ZdtCan_SendExt(hcan, ZdtCan_MakeExtId(addr), cmd, sizeof(cmd));
}