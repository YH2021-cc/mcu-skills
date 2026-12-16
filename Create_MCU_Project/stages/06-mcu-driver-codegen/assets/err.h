/**
 * @file    err.h
 * @brief   统一错误码
 * @details 0 = 成功，负数 = 错误；按模块分段。
 *          生成位置：common/err.h。本头文件不依赖 HAL/标准库/业务层，所有层均可包含；
 *          厂商状态在 BSP 内部映射；common 不得反向包含任何上层。
 */
#ifndef MCU_ERR_H
#define MCU_ERR_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    /* 通用错误 */
    ERR_OK              = 0,
    ERR_GENERAL         = -1,
    ERR_TIMEOUT         = -2,
    ERR_BUSY            = -3,
    ERR_NO_MEM          = -4,
    ERR_NO_RESOURCE     = -5,
    ERR_NOT_INIT        = -6,
    ERR_INVALID_STATE   = -7,
    ERR_NOT_SUPPORT     = -8,
    ERR_NOT_IMPLEMENT   = -9,
    ERR_INVALID_PARAM   = -10,
    ERR_NULL_PTR        = -11,
    ERR_INVALID_DATA    = -12,
    ERR_OUT_OF_RANGE    = -13,
    ERR_FORBIDDEN       = -14,
    ERR_ABORTED         = -15,
    ERR_OVERFLOW        = -16,
    ERR_UNDERFLOW       = -17,
    ERR_CRC             = -18,
    ERR_NOT_READY       = -19,
    ERR_ALREADY_INIT    = -20,
    ERR_IO              = -21,
    ERR_QUEUE_FULL      = -22,
    ERR_QUEUE_EMPTY     = -23,
    ERR_LOCKED          = -24,

    /* UART / RS485 */
    ERR_UART              = -100,
    ERR_UART_PARITY       = -101,
    ERR_UART_FRAME        = -102,
    ERR_UART_OVERRUN      = -103,
    ERR_UART_NOISE        = -104,
    ERR_UART_RX_OVERFLOW  = -105,
    ERR_UART_TX_FULL      = -106,
    ERR_RS485             = -110,
    ERR_RS485_DIR_CTRL    = -111,
    ERR_RS485_COLLISION   = -112,

    /* I2C */
    ERR_I2C               = -130,
    ERR_I2C_NACK          = -131,
    ERR_I2C_ARBITRATION   = -132,
    ERR_I2C_BUS_BUSY      = -133,
    ERR_I2C_BUS_ERR       = -134,

    /* SPI */
    ERR_SPI               = -150,
    ERR_SPI_MODE_ERR      = -151,
    ERR_SPI_BUSY          = -152,
    ERR_SPI_OVERRUN       = -153,
    ERR_SPI_TX_UNDERRUN   = -154,
    ERR_SPI_CS_ERR        = -155,

    /* CAN */
    ERR_CAN               = -170,
    ERR_CAN_BIT_ERR       = -171,
    ERR_CAN_STUFF_ERR     = -172,
    ERR_CAN_CRC_ERR       = -173,
    ERR_CAN_FORM_ERR      = -174,
    ERR_CAN_ACK_ERR       = -175,
    ERR_CAN_ARB_LOST      = -176,
    ERR_CAN_BUS_OFF       = -177,

    /* Flash / EEPROM */
    ERR_FLASH             = -200,
    ERR_FLASH_ERASE       = -201,
    ERR_FLASH_WRITE       = -202,
    ERR_FLASH_READ        = -203,
    ERR_FLASH_PROTECT     = -204,
    ERR_FLASH_ALIGN       = -205,
    ERR_EEPROM            = -220,
    ERR_EEPROM_READ       = -221,
    ERR_EEPROM_WRITE      = -222,

    /* 协议 */
    ERR_PROTOCOL          = -250,
    ERR_PROTO_CMD_UNKNOWN = -251,
    ERR_PROTO_LEN_ERR     = -252,
    ERR_PROTO_ADDR_ERR    = -253,
    ERR_PROTO_FUNC_UNSUPPORT = -254,
    ERR_MODBUS            = -270,
    ERR_MODBUS_CRC        = -271,
    ERR_MODBUS_EXCEPTION  = -272,

    /* GPIO / ADC / PWM / TIM / DMA / EXTI */
    ERR_GPIO              = -300,
    ERR_GPIO_INVALID_PIN  = -301,
    ERR_ADC               = -310,
    ERR_ADC_TIMEOUT       = -311,
    ERR_PWM               = -320,
    ERR_PWM_CHANNEL       = -321,
    ERR_TIM               = -330,
    ERR_TIM_TIMEOUT       = -331,
    ERR_DMA               = -340,
    ERR_DMA_CHANNEL       = -341,
    ERR_DMA_TIMEOUT       = -342,
    ERR_EXTI              = -350,
    ERR_EXTI_INVALID_LINE = -351
} err_t;

/**
 * @brief  错误码转可读字符串
 * @param[in] err 错误码
 * @return 静态字符串；未知错误返回 "Unknown error"
 */
const char *err_to_str(err_t err);

/**
 * @brief  判断是否成功
 * @param[in] err 错误码
 * @return true=ERR_OK
 */
bool err_is_ok(err_t err);

#endif /* MCU_ERR_H */
