/**
 * @file    ui_comp_mention.h
 * @brief   LVGL v8 Mention alias to autocomplete
 */
#ifndef UI_COMP_MENTION_H
#define UI_COMP_MENTION_H

#include "ui_comp_autocomplete.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ui_comp_autocomplete_t ui_comp_mention_t;
typedef ui_comp_autocomplete_cfg_t ui_comp_mention_cfg_t;
typedef ui_comp_autocomplete_cb_t ui_comp_mention_cb_t;
#define ui_comp_mention_init ui_comp_autocomplete_init
#define ui_comp_mention_destroy ui_comp_autocomplete_destroy
#define ui_comp_mention_set_text ui_comp_autocomplete_set_text
#define ui_comp_mention_get_text ui_comp_autocomplete_get_text

#ifdef __cplusplus
}
#endif

#endif /* UI_COMP_MENTION_H */
