/**
 * @file    component_template.h
 * @brief   [器件名] 驱动（Components 层，C 面向对象）
 * @note    使用 BSP 的 gpio/delay；引脚来自 BSP/bsp_pin_map.h
 */
#ifndef COMPONENT_TEMPLATE_H
#define COMPONENT_TEMPLATE_H

#include <stdint.h>
#include "bsp_common.h"   /* bsp_status_t */
#include "bsp_pin_map.h"  /* GPIO_TypeDef + PORT/PIN 别名 */

/* ==================== 配置（static const，放 Flash） ==================== */
/**
 * @brief [器件] 实例配置
 */
struct component_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口（来自 BSP） */
    uint16_t data_pin;             /* 数据脚引脚（来自 BSP） */
    uint32_t timeout_ms;           /* 单次等待超时，单位 ms */
};

/* ==================== 数据 ==================== */
/**
 * @brief [器件] 采样数据
 */
struct component_data {
    float value;        /* [含义]，单位 [单位] */
    uint32_t tick_ms;   /* 采样时间戳，单位 ms */
};

/* ==================== 实例状态（放 RAM） ==================== */
/**
 * @brief [器件] 实例状态
 */
struct component_state {
    uint8_t is_ready;        /* 1=初始化完成 */
    uint32_t last_read_ms;   /* 上次读取时刻 */
    uint16_t err_count;      /* 连续错误计数 */
};

struct component_dev;

/* ==================== 虚表（static const，放 Flash） ==================== */
/**
 * @brief [器件] 操作虚表
 */
struct component_ops {
    bsp_status_t (*init)(struct component_dev *p_self);
    bsp_status_t (*read)(struct component_dev *p_self, struct component_data *p_out);
};

/* ==================== 实例（放 RAM） ==================== */
/**
 * @brief [器件] 实例
 */
struct component_dev {
    const struct component_ops *ops_ptr;   /* 虚表指针 */
    const struct component_cfg *cfg_ptr;   /* 配置指针 */
    struct component_state state;          /* 实例状态 */
};

/* ==================== 对外接口 ==================== */
bsp_status_t component_init(struct component_dev *p_self, const struct component_cfg *p_cfg);
bsp_status_t component_read(struct component_dev *p_self, struct component_data *p_out);

#endif /* COMPONENT_TEMPLATE_H */
