# Host 娴嬭瘯锛圥C 涓婅窇绾€昏緫锛?
> 鐩殑锛氫笉鎺ョ‖浠讹紝鍏堥獙璇佺姸鎬佹満銆佸崗璁В鏋愩€佹樉绀烘牸寮忓寲銆佹寜閿秷鎶栥€乷ps 鍒嗗彂绛夌函閫昏緫銆?> 涓嶆浛浠ｇ‖浠惰仈璋冿紱浣嗚兘鎸′綇澶ч儴鍒?閫昏緫鍐欓敊"鐨勪綆绾ч棶棰樸€?
## 涓€銆佺洰褰曠粨鏋?
```
tests/
鈹斺攢鈹€ host/
    鈹溾攢鈹€ hal_stub/
    鈹?  鈹溾攢鈹€ stm32f1xx_hal.h      # 鏈€灏?HAL 妗?    鈹?  鈹斺攢鈹€ hal_stub.c           # HAL 鍑芥暟绌哄疄鐜?鍙帶鐘舵€?    鈹溾攢鈹€ fake/
    鈹?  鈹溾攢鈹€ fake_gpio.h/.c       # 鍙帶 GPIO 璇诲啓
    鈹?  鈹斺攢鈹€ fake_ops.h/.c        # 鍋?ops锛堥┍鍔?璁惧锛?    鈹溾攢鈹€ test_state_machine.c
    鈹溾攢鈹€ test_key_debounce.c
    鈹溾攢鈹€ test_display_format.c
    鈹斺攢鈹€ run_host_tests.ps1       # 涓€閿紪璇?杩愯
```

## 浜屻€佹祴浠€涔?
| 閫傚悎 host 娴?| 涓嶉€傚悎 host 娴?|
| --- | --- |
| 鐘舵€佹満杩佺Щ | 鐪熷疄 GPIO 鏃跺簭 |
| 鍗忚缁勫抚/瑙ｆ瀽 | 鐪熷疄 UART 涓柇 |
| 鏄剧ず鍐呭鏍煎紡鍖?| 灞忓箷鍒锋柊/浜害 |
| 鎸夐敭娑堟姈绠楁硶 | 鐪熷疄鎸夐敭鎶栧姩 |
| ops 鍒嗗彂/澶氭€佽皟鐢?| 纭欢鐢垫皵鐗规€?|

## 涓夈€丠AL 妗?
鍙疄鐜颁唬鐮佺湡姝ｈ皟鐢ㄧ殑 HAL 绗﹀彿锛?
```c
/* tests/host/hal_stub/stm32f1xx_hal.h */
#ifndef STM32F1XX_HAL_H
#define STM32F1XX_HAL_H
#include <stdint.h>

typedef struct { volatile uint32_t CRL, CRH, IDR, ODR, BSRR, BRR, LCKR; } GPIO_TypeDef;
typedef enum { GPIO_PIN_RESET = 0, GPIO_PIN_SET = 1 } GPIO_PinState;
typedef struct { uint32_t Pin, Mode, Pull, Speed; } GPIO_InitTypeDef;

#define GPIOA ((GPIO_TypeDef *)0x40010800UL)
#define GPIOB ((GPIO_TypeDef *)0x40010C00UL)
#define GPIO_PIN_0 ((uint16_t)0x0001)
/* ...鎸夐渶琛ラ綈 */

void HAL_GPIO_Init(GPIO_TypeDef *port, GPIO_InitTypeDef *init);
void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin);
#endif
```

`hal_stub.c` 鍙敤涓€涓暟缁勮褰曞啓寮曡剼鍘嗗彶锛屼緵鏂█锛?
```c
void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state)
{
    g_last_port = port;
    g_last_pin = pin;
    g_last_state = state;
}
```

## 鍥涖€佺函閫昏緫娴嬭瘯绀轰緥

```c
/* tests/host/test_state_machine.c */
#include <assert.h>
#include <stdio.h>
#include "app_example.h"

int main(void)
{
    app_example_init();

    /* 鍒濆搴斾负 IDLE */
    assert(app_example_state_get() == APP_EXAMPLE_IDLE);

    /* 杩欓噷閫氳繃 fake 娉ㄥ叆鎸夐敭浜嬩欢锛屾柇瑷€鐘舵€佽縼绉?*/
    printf("test_state_machine: PASS\n");
    return 0;
}
```

濡傛灉鐘舵€佹満鍑芥暟渚濊禆鎸夐敭/鏄剧ず/铚傞福鍣ㄦ湇鍔★紝鐢?fake 瀹炵幇鏇挎崲锛?
```c
app_status_t app_keys_poll(struct app_key_event *p_event) { /* 杩斿洖棰勮浜嬩欢 */ }
app_status_t app_display_show_idle(void) { return APP_OK; }
```

> 鍙浛鎹㈣娴嬫ā鍧楃殑渚濊禆锛屼笉瑕佷负浜嗘祴璇曟敼鐢熶骇浠ｇ爜锛涘繀瑕佹椂鎶婄函閫昏緫鎶芥垚鐙珛鍑芥暟/鏂囦欢銆?
## 浜斻€佺紪璇戜笌杩愯

```bash
gcc -std=c11 -Wall -Wextra \
    -Itests/host/hal_stub -Itests/host/fake \
    -IBSP -IApp -IComponents/xxx \
    tests/host/test_state_machine.c \
    tests/host/hal_stub/hal_stub.c \
    App/app_example.c ... \
    -o build/test_state_machine

./build/test_state_machine
```

Windows PowerShell 涓€閿剼鏈 `assets/run_host_tests.ps1`銆?
> 涓嶉渶瑕?Makefile锛汣Make/Keil 浠嶈礋璐ｇ洰鏍囧伐绋嬶紝host 娴嬭瘯鍙槸鐙珛 gcc 鍛戒护銆?
## 鍏€佹祴璇曚笌鐩爣宸ョ▼闅旂

- `tests/host` 涓嶅姞鍏?Keil/CMake 鐩爣宸ョ▼
- 妗╂枃浠跺彧鏀?`tests/host`锛屼笉姹℃煋 `Drivers/`
- 琚祴 `.c` 鐩存帴缂栬瘧杩涙潵锛屼笉澶嶅埗涓€浠?- fake 渚濊禆閫氳繃閾炬帴鏇挎崲锛堝悓鍚嶇鍙凤級鎴栨帴鍙ｆ敞鍏?
## 涓冦€佽嚜妫€

- [ ] 绾€昏緫锛堢姸鎬佹満/鍗忚/鏍煎紡鍖?娑堟姈锛夋湁 host 娴嬭瘯
- [ ] HAL 妗╁彧瀹炵幇鐢ㄥ埌鐨勭鍙?- [ ] fake 鍙帶锛岃兘娉ㄥ叆鎸変笅/閲婃斁/閿欒
- [ ] 娴嬭瘯涓嶄緷璧栫湡瀹炵‖浠?- [ ] 娴嬭瘯浠ｇ爜涓嶈繘鐩爣鍥轰欢
- [ ] `run_host_tests.ps1` 鑳戒竴閿紪璇?杩愯

