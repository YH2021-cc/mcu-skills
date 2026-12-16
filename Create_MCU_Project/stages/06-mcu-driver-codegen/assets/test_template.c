/**
 * @file test_template.c
 * @brief Minimal host test for the FSM template.
 *
 * Compile example (from project root):
 *   gcc -std=c99 -Wall -Wextra -Werror \
 *       -Icommon -Imiddleware \
 *       common/err.c middleware/mw_fsm.c tests/test_template.c -o build/test_fsm
 */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include "err.h"
#include "mw_fsm.h"

static void state_entry(mw_fsm_t *p_fsm)
{
    (void)p_fsm;
}
static void state_run(mw_fsm_t *p_fsm)
{
    (void)p_fsm;
}
static void state_exit(mw_fsm_t *p_fsm)
{
    (void)p_fsm;
}

static const mw_fsm_state_t s_idle = {
    .id = 1U, .p_name = "idle", .on_entry = state_entry,
    .on_run = state_run, .on_exit = state_exit
};
static const mw_fsm_state_t s_run = {
    .id = 2U, .p_name = "run", .on_entry = state_entry,
    .on_run = state_run, .on_exit = state_exit
};

int main(void)
{
    mw_fsm_t fsm;

    assert(mw_fsm_init(&fsm, &s_idle) == ERR_OK);
    assert(fsm.p_current == &s_idle);

    assert(mw_fsm_request(&fsm, &s_run) == ERR_OK);
    assert(fsm.p_next == &s_run);
    mw_fsm_run(&fsm);
    assert(fsm.p_current == &s_run);
    assert(fsm.p_next == NULL);

    /* Same event in another state would be a different test case. */
    assert(mw_fsm_request(NULL, &s_run) == ERR_NULL_PTR);
    assert(mw_fsm_request(&fsm, NULL) == ERR_INVALID_PARAM);

    puts("test_fsm: PASS");
    return 0;
}
