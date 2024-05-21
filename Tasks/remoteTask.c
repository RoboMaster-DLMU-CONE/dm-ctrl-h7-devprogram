#include "string.h"
#include "usart.h"
#include "remoteTask.h"
#include "main.h"
#include "detect_task.h"

// Define constants
#define SBUS_HEAD 0X0F
#define SBUS_END 0X00
#define RC_FRAME_LENGTH 18
#define RC_CHANNAL_ERROR_VALUE 700

// External variables
extern UART_HandleTypeDef huart5;
extern DMA_HandleTypeDef hdma_uart5_rx;

// Remote control data
remoter_t remoter;
RC_ctrl_t rc_ctrl;

// Receive buffers
static uint8_t sbus_rx_buf[2][BUFF_SIZE];

static int16_t RC_abs(int16_t value)
{
    return value > 0 ? value : -value;
}

// SBUS to RC protocol conversion
static void sbus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl)
{
    if (sbus_buf == NULL || rc_ctrl == NULL)
    {
        return;
    }

    rc_ctrl->rc.ch[0] = (sbus_buf[0] | (sbus_buf[1] << 8)) & 0x07ff;
    rc_ctrl->rc.ch[1] = ((sbus_buf[1] >> 3) | (sbus_buf[2] << 5)) & 0x07ff;
    rc_ctrl->rc.ch[2] = ((sbus_buf[2] >> 6) | (sbus_buf[3] << 2) | (sbus_buf[4] << 10)) & 0x07ff;
    rc_ctrl->rc.ch[3] = ((sbus_buf[4] >> 1) | (sbus_buf[5] << 7)) & 0x07ff;
    rc_ctrl->rc.s[0] = ((sbus_buf[5] >> 4) & 0x0003);
    rc_ctrl->rc.s[1] = ((sbus_buf[5] >> 4) & 0x000C) >> 2;
    rc_ctrl->mouse.x = sbus_buf[6] | (sbus_buf[7] << 8);
    rc_ctrl->mouse.y = sbus_buf[8] | (sbus_buf[9] << 8);
    rc_ctrl->mouse.z = sbus_buf[10] | (sbus_buf[11] << 8);
    rc_ctrl->mouse.press_l = sbus_buf[12];
    rc_ctrl->mouse.press_r = sbus_buf[13];
    rc_ctrl->key.v = sbus_buf[14] | (sbus_buf[15] << 8);
    rc_ctrl->rc.ch[4] = sbus_buf[16] | (sbus_buf[17] << 8);

    rc_ctrl->rc.ch[0] -= RC_CH_VALUE_OFFSET;
    rc_ctrl->rc.ch[1] -= RC_CH_VALUE_OFFSET;
    rc_ctrl->rc.ch[2] -= RC_CH_VALUE_OFFSET;
    rc_ctrl->rc.ch[3] -= RC_CH_VALUE_OFFSET;
    rc_ctrl->rc.ch[4] -= RC_CH_VALUE_OFFSET;
}

// SBUS frame parse function
void sbus_frame_parse(remoter_t *remoter, uint8_t *buf)
{
    if ((buf[0] != SBUS_HEAD) || (buf[24] != SBUS_END))
        return;

    if (buf[23] == 0x0C)
        remoter->online = 0;
    else
        remoter->online = 1;

    remoter->rc.ch[0] = ((buf[1] | buf[2] << 8) & 0x07FF);
    remoter->rc.ch[1] = ((buf[2] >> 3 | buf[3] << 5) & 0x07FF);
    remoter->rc.ch[2] = ((buf[3] >> 6 | buf[4] << 2 | buf[5] << 10) & 0x07FF);
    remoter->rc.ch[3] = ((buf[5] >> 1 | buf[6] << 7) & 0x07FF);
    remoter->rc.ch[4] = ((buf[6] >> 4 | buf[7] << 4) & 0x07FF);
    remoter->rc.ch[5] = ((buf[7] >> 7 | buf[8] << 1 | buf[9] << 9) & 0x07FF);
    remoter->rc.ch[6] = ((buf[9] >> 2 | buf[10] << 6) & 0x07FF);
    remoter->rc.ch[7] = ((buf[10] >> 5 | buf[11] << 3) & 0x07FF);
    remoter->rc.ch[8] = ((buf[12] | buf[13] << 8) & 0x07FF);
    remoter->rc.ch[9] = ((buf[13] >> 3 | buf[14] << 5) & 0x07FF);
}

// UART Rx Event Callback
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == UART5)
    {
        if (Size <= BUFF_SIZE)
        {
            HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, BUFF_SIZE*2);
            sbus_frame_parse(&remoter, rx_buff);
        }
        else
        {
            HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, BUFF_SIZE*2);
            memset(rx_buff, 0, BUFF_SIZE);
        }
    }
}

// UART Error Callback
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == UART5)
    {
        HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, BUFF_SIZE*2);
        memset(rx_buff, 0, BUFF_SIZE);
    }
}

// Remote control initialization
void remote_control_init(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart5, sbus_rx_buf[0], BUFF_SIZE);
}

// Get remote control data point
const RC_ctrl_t *get_remote_control_point(void)
{
    return &rc_ctrl;
}

// Check for remote control data errors
uint8_t RC_data_is_error(void)
{
    if (RC_abs(rc_ctrl.rc.ch[0]) > RC_CHANNAL_ERROR_VALUE) goto error;
    if (RC_abs(rc_ctrl.rc.ch[1]) > RC_CHANNAL_ERROR_VALUE) goto error;
    if (RC_abs(rc_ctrl.rc.ch[2]) > RC_CHANNAL_ERROR_VALUE) goto error;
    if (RC_abs(rc_ctrl.rc.ch[3]) > RC_CHANNAL_ERROR_VALUE) goto error;
    if (rc_ctrl.rc.s[0] == 0) goto error;
    if (rc_ctrl.rc.s[1] == 0) goto error;
    return 0;

error:
    rc_ctrl.rc.ch[0] = 0;
    rc_ctrl.rc.ch[1] = 0;
    rc_ctrl.rc.ch[2] = 0;
    rc_ctrl.rc.ch[3] = 0;
    rc_ctrl.rc.ch[4] = 0;
    rc_ctrl.rc.s[0] = RC_SW_DOWN;
    rc_ctrl.rc.s[1] = RC_SW_DOWN;
    rc_ctrl.mouse.x = 0;
    rc_ctrl.mouse.y = 0;
    rc_ctrl.mouse.z = 0;
    rc_ctrl.mouse.press_l = 0;
    rc_ctrl.mouse.press_r = 0;
    rc_ctrl.key.v = 0;
    return 1;
}

void solve_RC_lost(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart5, sbus_rx_buf[0], BUFF_SIZE);
}

void solve_data_error(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart5, sbus_rx_buf[0], BUFF_SIZE);
}
