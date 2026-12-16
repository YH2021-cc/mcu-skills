/**
 * @file mw_static_pool.h
 * @brief 固定大小块的静态对象池模板（无 malloc，带代次防 ABA）.
 *
 * 使用限制：
 * - 块大小为编译期固定值；对象必须不超过 MW_POOL_BLOCK_BYTES；
 * - 块按 8 字节对齐；需要更大对齐的对象请调整 union/配置；
 * - 句柄带 16 位代次，free 后旧句柄不会取到已复用槽；
 * - 不能跨 RTOS 任务/ISR 并发使用同一池；需要时由调用方加锁或单所有者.
 */
#ifndef MW_STATIC_POOL_H
#define MW_STATIC_POOL_H

#include <stddef.h>
#include <stdint.h>
#include "err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MW_POOL_MAX_SLOTS 4U
#define MW_POOL_BLOCK_BYTES 64U

typedef uint32_t mw_pool_handle_t;
#define MW_POOL_HANDLE_INVALID 0U

typedef union mw_pool_align_u {
    uint64_t align_u64;                          /**< 强制 8 字节对齐 */
    uint8_t bytes[MW_POOL_BLOCK_BYTES];
} mw_pool_align_t;

typedef struct mw_pool_slot_s {
    uint8_t used;
    uint16_t generation;
    mw_pool_align_t block;
} mw_pool_slot_t;

typedef struct mw_pool_s {
    mw_pool_slot_t slots[MW_POOL_MAX_SLOTS];
} mw_pool_t;

/** @brief 清零池；必须在其他池 API 前调用. */
void mw_pool_init(mw_pool_t *p_pool);

/**
 * @brief 分配一个块.
 * @param p_pool  池.
 * @param size    对象字节数（<= MW_POOL_BLOCK_BYTES）.
 * @param p_handle 输出句柄；ERR_OK 时有效.
 * @param pp_mem   输出块地址；ERR_OK 时有效.
 * @return ERR_OK / ERR_NULL_PTR / ERR_INVALID_PARAM / ERR_NO_RESOURCE.
 */
err_t mw_pool_alloc(mw_pool_t *p_pool,
                    size_t size,
                    mw_pool_handle_t *p_handle,
                    void **pp_mem);

/** @brief 释放块；旧句柄失效，重复释放返回 ERR_INVALID_STATE. */
err_t mw_pool_free(mw_pool_t *p_pool, mw_pool_handle_t handle);

/** @brief 按句柄取块地址；无效/陈旧句柄返回 NULL. */
void *mw_pool_get(mw_pool_t *p_pool, mw_pool_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif /* MW_STATIC_POOL_H */
