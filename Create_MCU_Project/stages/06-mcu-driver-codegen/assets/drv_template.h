/**
 * @file drv_template.h
 * @brief 板外设备驱动句柄模板（ops + 静态池）.
 *
 * 设计要点：
 * - 头文件不出现引脚/寄存器/HAL 类型；
 * - 驱动对象由静态池分配，禁止 malloc；
 * - 回调/操作表使用 void *p_ctx，支持多实例；
 * - 本模板用对象指针；如果存在“释放后旧指针仍被使用”的风险，
 *   改用 mw_static_pool 的 handle + 代次，不要依赖指针值判断有效性.
 * 实际驱动按芯片协议补充自己的句柄数据与操作.
 */
#ifndef DRV_TEMPLATE_H
#define DRV_TEMPLATE_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_TEMPLATE_MAX 2U

typedef struct drv_template_s drv_template_t;

typedef struct drv_template_cfg_s {
    uint32_t sample_period_ms;
} drv_template_cfg_t;

typedef struct drv_template_ops_s {
    err_t (*init)(void *p_ctx, const drv_template_cfg_t *p_cfg);
    err_t (*read)(void *p_ctx, uint8_t *p_out, uint16_t len);
    void  (*deinit)(void *p_ctx);
} drv_template_ops_t;

/** @brief 从静态池创建并初始化；失败返回 NULL 并清理池槽. */
drv_template_t *drv_template_create(const drv_template_ops_t *p_ops,
                                    void *p_ctx,
                                    const drv_template_cfg_t *p_cfg);

/** @brief 反初始化并归还静态池槽；幂等，NULL 安全. */
void drv_template_destroy(drv_template_t *p_dev);

/** @brief 通过统一包装调用 ops->read；检查句柄/ops/回调/参数. */
err_t drv_template_read(drv_template_t *p_dev, uint8_t *p_out, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* DRV_TEMPLATE_H */
