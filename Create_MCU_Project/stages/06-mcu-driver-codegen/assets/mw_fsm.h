/**
 * @file mw_fsm.h
 * @brief 小型状态机框架（当前/下一状态 + Entry/Run/Exit）.
 *
 * 运行模型：request 只设置 next，run 在主循环/任务中统一切换，
 * 再调用当前状态的 on_run；避免在 on_entry/on_exit 中立即切换导致递归.
 */
#ifndef MW_FSM_H
#define MW_FSM_H

#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct mw_fsm_s mw_fsm_t;
typedef struct mw_fsm_state_s mw_fsm_state_t;

typedef void (*mw_fsm_action_fn)(mw_fsm_t *p_fsm);

struct mw_fsm_state_s {
    uint8_t id;                       /**< 对外/日志用整数 id；指针只在模块内部使用 */
    const char *p_name;               /**< 调试名称，可为 NULL */
    mw_fsm_action_fn on_entry;        /**< 进入动作，可为 NULL */
    mw_fsm_action_fn on_run;          /**< 运行动作，可为 NULL */
    mw_fsm_action_fn on_exit;         /**< 退出动作，可为 NULL */
};

struct mw_fsm_s {
    const mw_fsm_state_t *p_current;  /**< 当前状态；初始化后不得为 NULL */
    const mw_fsm_state_t *p_next;     /**< 待切换状态；NULL 表示无 pending */
};

/**
 * @brief 初始化状态机.
 * @param p_fsm      状态机对象.
 * @param p_initial  初始状态（不能为 NULL）.
 * @return ERR_OK / ERR_NULL_PTR / ERR_INVALID_PARAM.
 */
err_t mw_fsm_init(mw_fsm_t *p_fsm, const mw_fsm_state_t *p_initial);

/**
 * @brief 请求切换；只记录 next，不立即执行 Exit/Entry.
 * @note 不应在 ISR 中直接调用；ISR 投递事件，由主循环串行处理.
 */
err_t mw_fsm_request(mw_fsm_t *p_fsm, const mw_fsm_state_t *p_next);

/**
 * @brief 每轮调用：先处理 pending 切换（Exit→Entry），再执行当前 on_run.
 */
void mw_fsm_run(mw_fsm_t *p_fsm);

#ifdef __cplusplus
}
#endif

#endif /* MW_FSM_H */
