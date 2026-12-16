/**
 * @file mw_fsm_table.c
 * @brief 转移列表状态机实现.
 */
#include <stddef.h>
#include "mw_fsm_table.h"

err_t mw_fsm_table_step(const mw_fsm_table_entry_t *p_table,
                        size_t count,
                        uint8_t *p_current,
                        uint16_t event,
                        void *p_ctx)
{
    size_t i;

    if ((p_table == NULL) || (p_current == NULL)) {
        return ERR_NULL_PTR;
    }
    if (count == 0U) {
        return ERR_INVALID_PARAM;
    }

    for (i = 0U; i < count; ++i) {
        if ((p_table[i].current == *p_current) && (p_table[i].event == event)) {
            if (p_table[i].action != NULL) {
                p_table[i].action(p_ctx);
            }
            *p_current = p_table[i].next;
            return ERR_OK;
        }
    }

    /* 未匹配：按项目策略可忽略/记日志/进安全态；模板默认忽略. */
    return ERR_NOT_SUPPORT;
}
