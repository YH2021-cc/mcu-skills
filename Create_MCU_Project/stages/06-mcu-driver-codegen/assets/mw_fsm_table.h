/**
 * @file mw_fsm_table.h
 * @brief 转移列表状态机（状态 + 事件 -> 下一状态 + 动作）.
 *
 * 匹配规则：从上到下、命中即停；通配行必须放在表尾. 查找 O(n)；
 * 表大且密集时按项目需要改成二维 O(1) 表.
 */
#ifndef MW_FSM_TABLE_H
#define MW_FSM_TABLE_H

#include <stddef.h>
#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*mw_fsm_table_action_fn)(void *p_ctx);

typedef struct mw_fsm_table_entry_s {
    uint8_t current;
    uint16_t event;
    uint8_t next;
    mw_fsm_table_action_fn action;   /**< 转移时执行；可为 NULL */
} mw_fsm_table_entry_t;

/**
 * @brief 按当前状态/事件查表并执行动作.
 * @param p_table    转移表（static const）.
 * @param count      表项数.
 * @param p_current  当前状态（输入/输出）.
 * @param event      事件.
 * @param p_ctx      传给 action 的上下文.
 * @return ERR_OK 已找到并处理；ERR_NOT_SUPPORT 无匹配（事件被忽略，当前状态不变）.
 */
err_t mw_fsm_table_step(const mw_fsm_table_entry_t *p_table,
                        size_t count,
                        uint8_t *p_current,
                        uint16_t event,
                        void *p_ctx);

#ifdef __cplusplus
}
#endif

#endif /* MW_FSM_TABLE_H */
