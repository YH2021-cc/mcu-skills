/**
 * @file    err.c
 * @brief   统一错误码实现（生成位置：common/err.c）
 * @details 不 include HAL/业务/硬件头；err_to_str() 可在 RELEASE 裁剪.
 */
#include "err.h"

const char *err_to_str(err_t err)
{
    switch (err) {
        case ERR_OK:              return "OK";
        case ERR_GENERAL:         return "General error";
        case ERR_TIMEOUT:         return "Timeout";
        case ERR_BUSY:            return "Busy";
        case ERR_NO_MEM:          return "No memory";
        case ERR_NO_RESOURCE:     return "No resource";
        case ERR_NOT_INIT:        return "Not initialized";
        case ERR_INVALID_STATE:   return "Invalid state";
        case ERR_NOT_SUPPORT:     return "Not supported";
        case ERR_NOT_IMPLEMENT:   return "Not implemented";
        case ERR_INVALID_PARAM:   return "Invalid param";
        case ERR_NULL_PTR:        return "Null pointer";
        case ERR_INVALID_DATA:    return "Invalid data";
        case ERR_OUT_OF_RANGE:    return "Out of range";
        case ERR_FORBIDDEN:       return "Forbidden";
        case ERR_ABORTED:         return "Aborted";
        case ERR_OVERFLOW:        return "Overflow";
        case ERR_UNDERFLOW:       return "Underflow";
        case ERR_CRC:             return "CRC error";
        case ERR_NOT_READY:       return "Not ready";
        case ERR_ALREADY_INIT:    return "Already initialized";
        case ERR_IO:              return "IO error";
        case ERR_QUEUE_FULL:      return "Queue full";
        case ERR_QUEUE_EMPTY:     return "Queue empty";
        case ERR_LOCKED:          return "Locked";

        case ERR_UART:            return "UART error";
        case ERR_UART_PARITY:     return "UART parity error";
        case ERR_UART_FRAME:      return "UART frame error";
        case ERR_UART_OVERRUN:    return "UART overrun";
        case ERR_UART_NOISE:      return "UART noise";
        case ERR_UART_RX_OVERFLOW:return "UART RX overflow";
        case ERR_UART_TX_FULL:    return "UART TX full";
        case ERR_RS485:           return "RS485 error";
        case ERR_RS485_DIR_CTRL:  return "RS485 direction control error";
        case ERR_RS485_COLLISION: return "RS485 collision";

        case ERR_I2C:             return "I2C error";
        case ERR_I2C_NACK:        return "I2C NACK";
        case ERR_I2C_ARBITRATION: return "I2C arbitration lost";
        case ERR_I2C_BUS_BUSY:    return "I2C bus busy";
        case ERR_I2C_BUS_ERR:     return "I2C bus error";

        case ERR_SPI:             return "SPI error";
        case ERR_SPI_MODE_ERR:    return "SPI mode error";
        case ERR_SPI_BUSY:        return "SPI busy";
        case ERR_SPI_OVERRUN:     return "SPI overrun";
        case ERR_SPI_TX_UNDERRUN: return "SPI TX underrun";
        case ERR_SPI_CS_ERR:      return "SPI CS error";

        case ERR_CAN:             return "CAN error";
        case ERR_CAN_BIT_ERR:     return "CAN bit error";
        case ERR_CAN_STUFF_ERR:   return "CAN stuff error";
        case ERR_CAN_CRC_ERR:     return "CAN CRC error";
        case ERR_CAN_FORM_ERR:    return "CAN form error";
        case ERR_CAN_ACK_ERR:     return "CAN ACK error";
        case ERR_CAN_ARB_LOST:    return "CAN arbitration lost";
        case ERR_CAN_BUS_OFF:     return "CAN bus off";

        case ERR_FLASH:           return "Flash error";
        case ERR_FLASH_ERASE:     return "Flash erase error";
        case ERR_FLASH_WRITE:     return "Flash write error";
        case ERR_FLASH_READ:      return "Flash read error";
        case ERR_FLASH_PROTECT:   return "Flash protected";
        case ERR_FLASH_ALIGN:     return "Flash alignment error";
        case ERR_EEPROM:          return "EEPROM error";
        case ERR_EEPROM_READ:     return "EEPROM read error";
        case ERR_EEPROM_WRITE:    return "EEPROM write error";

        case ERR_PROTOCOL:        return "Protocol error";
        case ERR_PROTO_CMD_UNKNOWN:return "Unknown protocol command";
        case ERR_PROTO_LEN_ERR:   return "Protocol length error";
        case ERR_PROTO_ADDR_ERR:  return "Protocol address error";
        case ERR_PROTO_FUNC_UNSUPPORT:return "Protocol function unsupported";
        case ERR_MODBUS:          return "Modbus error";
        case ERR_MODBUS_CRC:      return "Modbus CRC error";
        case ERR_MODBUS_EXCEPTION:return "Modbus exception";

        case ERR_GPIO:            return "GPIO error";
        case ERR_GPIO_INVALID_PIN:return "GPIO invalid pin";
        case ERR_ADC:             return "ADC error";
        case ERR_ADC_TIMEOUT:     return "ADC timeout";
        case ERR_PWM:             return "PWM error";
        case ERR_PWM_CHANNEL:     return "PWM invalid channel";
        case ERR_TIM:             return "Timer error";
        case ERR_TIM_TIMEOUT:     return "Timer timeout";
        case ERR_DMA:             return "DMA error";
        case ERR_DMA_CHANNEL:     return "DMA invalid channel";
        case ERR_DMA_TIMEOUT:     return "DMA timeout";
        case ERR_EXTI:            return "EXTI error";
        case ERR_EXTI_INVALID_LINE:return "EXTI invalid line";

        default:                  return "Unknown error";
    }
}

bool err_is_ok(err_t err)
{
    return (err == ERR_OK) ? true : false;
}
