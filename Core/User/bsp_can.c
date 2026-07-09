#include "main.h"
#include "can.h"
#include "gpio.h"
#include "string.h"
#include "bsp_can.h"

void can_send(void)
{
    CAN_FilterTypeDef filter;
    memset(&filter, 0, sizeof(filter));
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = 0;
    filter.FilterIdLow = 0;
    filter.FilterMaskIdHigh = 0;
    filter.FilterMaskIdLow = 0;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0;
    filter.FilterActivation = ENABLE;
    filter.SlaveStartFilterBank = 14;

    (void)HAL_CAN_ConfigFilter(&hcan1, &filter);
    (void)HAL_CAN_Start(&hcan1);

    CAN_TxHeaderTypeDef tx_header;
    uint8_t data[5] = {0xF3, 0xAB, 0x01, 0x00, 0x6B};
    uint32_t mailbox;

    memset(&tx_header, 0, sizeof(tx_header));
    tx_header.IDE = CAN_ID_EXT;
    tx_header.ExtId = 0x00000100;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = 5;
    tx_header.TransmitGlobalTime = DISABLE;

    if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) > 0U) {
        (void)HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
    }
    
}