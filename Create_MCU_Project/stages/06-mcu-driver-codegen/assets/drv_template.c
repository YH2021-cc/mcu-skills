/**
 * @file drv_template.c
 * @brief 板外设备驱动句柄模板实现.
 */
#include <stddef.h>
#include <string.h>
#include "drv_template.h"

struct drv_template_s {
    const drv_template_ops_t *p_ops;
    void *p_ctx;
    uint8_t in_use;
};

static drv_template_t g_drv_template_pool[DRV_TEMPLATE_MAX];

drv_template_t *drv_template_create(const drv_template_ops_t *p_ops,
                                    void *p_ctx,
                                    const drv_template_cfg_t *p_cfg)
{
    size_t i;

    if ((p_ops == NULL) || (p_ops->init == NULL) || (p_cfg == NULL)) {
        return NULL;
    }

    for (i = 0U; i < DRV_TEMPLATE_MAX; ++i) {
        if (g_drv_template_pool[i].in_use == 0U) {
            drv_template_t *p_dev = &g_drv_template_pool[i];

            (void)memset(p_dev, 0, sizeof(*p_dev));
            p_dev->p_ops = p_ops;
            p_dev->p_ctx = p_ctx;
            p_dev->in_use = 1U;

            if (p_ops->init(p_ctx, p_cfg) != ERR_OK) {
                (void)memset(p_dev, 0, sizeof(*p_dev));
                return NULL;
            }
            return p_dev;
        }
    }
    return NULL;
}

void drv_template_destroy(drv_template_t *p_dev)
{
    if ((p_dev == NULL) || (p_dev->in_use == 0U)) {
        return;
    }
    if ((p_dev->p_ops != NULL) && (p_dev->p_ops->deinit != NULL)) {
        p_dev->p_ops->deinit(p_dev->p_ctx);
    }
    (void)memset(p_dev, 0, sizeof(*p_dev));
}

err_t drv_template_read(drv_template_t *p_dev, uint8_t *p_out, uint16_t len)
{
    if (p_dev == NULL) {
        return ERR_NULL_PTR;
    }
    if (p_dev->in_use == 0U) {
        return ERR_NOT_INIT;
    }
    if ((p_dev->p_ops == NULL) || (p_dev->p_ops->read == NULL)) {
        return ERR_NOT_INIT;
    }
    if ((p_out == NULL) || (len == 0U)) {
        return ERR_INVALID_PARAM;
    }
    return p_dev->p_ops->read(p_dev->p_ctx, p_out, len);
}
