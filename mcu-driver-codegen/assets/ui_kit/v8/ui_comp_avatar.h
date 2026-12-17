/**
 * @file    ui_comp_avatar.h
 * @brief   LVGL v8 文字头像
 */
#ifndef UI_COMP_AVATAR_H
#define UI_COMP_AVATAR_H

#include <stdbool.h>
#include "lvgl.h"
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ui_comp_avatar_s ui_comp_avatar_t;

typedef struct {
    const char *p_text;
    int32_t size;       /* 0 -> 40 */
    bool round;
} ui_comp_avatar_cfg_t;

struct ui_comp_avatar_s {
    lv_obj_t *p_root;
    lv_obj_t *p_label;
};

err_t ui_comp_avatar_init(ui_comp_avatar_t *p_avatar, lv_obj_t *p_parent,
                          const ui_comp_avatar_cfg_t *p_cfg);
void ui_comp_avatar_destroy(ui_comp_avatar_t *p_avatar);
void ui_comp_avatar_set_text(ui_comp_avatar_t *p_avatar, const char *p_text);

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_AVATAR_H */
