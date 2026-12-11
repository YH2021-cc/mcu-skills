/**
 * @file    combined_driver_template.c
 * @brief   [器件名] 驱动实现（Driver 层，C 面向对象）
 * @note    硬件访问只通过 Port；时序必须用 port_delay_us()（硬件延时）
 */
#include "combined_driver_template.h"
#include "port_delay.h"
#include "port_gpio.h"

/* ==================== 私有函数声明 ==================== */
static port_status_t prv_component_init(struct component_dev *p_self);
static port_status_t prv_component_read(struct component_dev *p_self,
                                       struct component_data *p_out);

/* ==================== 虚表（放 Flash） ==================== */
static const struct component_ops s_component_ops = {
    .init = prv_component_init,
    .read = prv_component_read,
};

/* ==================== 私有实现 ==================== */
static port_status_t prv_component_init(struct component_dev *p_self)
{
    /* 1. 配置数据脚（开漏/输入，按器件要求）
       2. 上电稳定延时（硬件延时）
       3. 自检/读 ID
       4. 置就绪 */
    port_gpio_init_output_od(p_self->cfg_ptr->data_port_ptr, p_self->cfg_ptr->data_pin);
    port_delay_ms(1000U);
    p_self->state.is_ready = 1U;
    return PORT_OK;
}

static port_status_t prv_component_read(struct component_dev *p_self,
                                       struct component_data *p_out)
{
    if (p_out == 0 || p_self->state.is_ready == 0U) {
        return PORT_ERR_NOT_READY;
    }

    /* TODO: 按器件协议实现；位时序用 port_delay_us()（DWT/TIM），禁止软件空循环 */
    p_out->value = 0.0f;
    p_out->tick_ms = port_tick_get();
    p_self->state.last_read_ms = p_out->tick_ms;
    return PORT_OK;
}

/* ==================== 对外接口 ==================== */
port_status_t component_init(struct component_dev *p_self,
                            const struct component_cfg *p_cfg)
{
    if (p_self == 0 || p_cfg == 0) {
        return PORT_ERR_PARAM;
    }

    p_self->ops_ptr = &s_component_ops;
    p_self->cfg_ptr = p_cfg;
    p_self->state.is_ready = 0U;
    p_self->state.last_read_ms = 0U;
    p_self->state.err_count = 0U;

    return p_self->ops_ptr->init(p_self);
}

port_status_t component_read(struct component_dev *p_self,
                            struct component_data *p_out)
{
    if (p_self == 0 || p_self->ops_ptr == 0 || p_self->cfg_ptr == 0) {
        return PORT_ERR_PARAM;
    }
    return p_self->ops_ptr->read(p_self, p_out);
}
