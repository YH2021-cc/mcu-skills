/**
 * @file    ui_comp_card.h
 * @brief   LVGL v9 卡片容器组件
 */
#ifndef UI_COMP_CARD_H
#define UI_COMP_CARD_H

#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    lv_obj_t *p_root;
} ui_comp_card_t;

typedef struct {
    const char *p_title;     /* 可选；NULL 表示无标题 */
} ui_comp_card_cfg_t;

err_t ui_comp_card_init(ui_comp_card_t *p_card, lv_obj_t *p_parent,
                        const ui_comp_card_cfg_t *p_cfg);
void ui_comp_card_destroy(ui_comp_card_t *p_card);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_CARD_H */
