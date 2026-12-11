/**
 * @file    combined_driver_template.h
 * @brief   器件驱动骨架（合并模式：Driver+Port 合一）
 * @note    多板/多实现/需桩测试时改用分离模式：
 *          Driver/<dev>/drv_<dev>.h + Port/port_<dev>.c
 */
#ifndef COMPONENT_TEMPLATE_H
#define COMPONENT_TEMPLATE_H

#include <stdint.h>
#include "port_common.h"   /* port_status_t */
#include "port_pin_map.h"  /* GPIO_TypeDef + PORT/PIN 别名 */

/* ==================== 配置（static const，放 Flash） ==================== */
/**
 * @brief [器件] 实例配置
 */
struct component_cfg {
    GPIO_TypeDef *data_port_ptr;   /* 数据脚端口（来自 Port） */
    uint16_t data_pin;             /* 数据脚引脚（来自 Port） */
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
    port_status_t (*init)(struct component_dev *p_self);
    port_status_t (*read)(struct component_dev *p_self, struct component_data *p_out);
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
port_status_t component_init(struct component_dev *p_self, const struct component_cfg *p_cfg);
port_status_t component_read(struct component_dev *p_self, struct component_data *p_out);

#endif /* COMPONENT_TEMPLATE_H */
