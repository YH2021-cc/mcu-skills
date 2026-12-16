/**
 * @file mw_fsm.c
 * @brief 小型状态机框架实现.
 */
#include <stddef.h>
#include "mw_fsm.h"

err_t mw_fsm_init(mw_fsm_t *p_fsm, const mw_fsm_state_t *p_initial)
{
    if (p_fsm == NULL) {
        return ERR_NULL_PTR;
    }
    if (p_initial == NULL) {
        return ERR_INVALID_PARAM;
    }

    p_fsm->p_current = p_initial;
    p_fsm->p_next = NULL;
    return ERR_OK;
}

err_t mw_fsm_request(mw_fsm_t *p_fsm, const mw_fsm_state_t *p_next)
{
    if (p_fsm == NULL) {
        return ERR_NULL_PTR;
    }
    if (p_fsm->p_current == NULL) {
        return ERR_NOT_INIT;
    }
    if (p_next == NULL) {
        return ERR_INVALID_PARAM;
    }

    p_fsm->p_next = p_next;
    return ERR_OK;
}

void mw_fsm_run(mw_fsm_t *p_fsm)
{
    if ((p_fsm == NULL) || (p_fsm->p_current == NULL)) {
        return;
    }

    if (p_fsm->p_next != NULL) {
        const mw_fsm_state_t *p_old = p_fsm->p_current;
        const mw_fsm_state_t *p_new = p_fsm->p_next;

        p_fsm->p_next = NULL;
        if (p_old->on_exit != NULL) {
            p_old->on_exit(p_fsm);
        }
        p_fsm->p_current = p_new;
        if (p_new->on_entry != NULL) {
            p_new->on_entry(p_fsm);
        }
    }

    if (p_fsm->p_current->on_run != NULL) {
        p_fsm->p_current->on_run(p_fsm);
    }
}
