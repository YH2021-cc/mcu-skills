/**
 * @file    test_template.c
 * @brief   Host 测试模板（纯逻辑，不接硬件）
 */
#include <assert.h>
#include <stdio.h>

/* 按实际模块替换 include */
#include "app_example.h"

int main(void)
{
    app_example_init();

    assert(app_example_state_get() == APP_EXAMPLE_IDLE);

    /* 通过 fake 注入按键/时钟，断言状态迁移与输出 */
    /* ... */

    printf("test_template: PASS\n");
    return 0;
}
