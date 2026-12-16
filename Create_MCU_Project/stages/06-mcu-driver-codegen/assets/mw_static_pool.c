/**
 * @file mw_static_pool.c
 * @brief 固定大小块静态对象池实现.
 */
#include <string.h>
#include "mw_static_pool.h"

static uint32_t pool_next_generation(uint32_t generation)
{
    uint32_t next = generation + 1U;
    if (next > 0xFFFFU) {
        next = 1U;
    }
    return next;
}

void mw_pool_init(mw_pool_t *p_pool)
{
    size_t i;

    if (p_pool == NULL) {
        return;
    }
    (void)memset(p_pool, 0, sizeof(*p_pool));
    for (i = 0U; i < MW_POOL_MAX_SLOTS; ++i) {
        p_pool->slots[i].generation = 1U;
    }
}

err_t mw_pool_alloc(mw_pool_t *p_pool,
                    size_t size,
                    mw_pool_handle_t *p_handle,
                    void **pp_mem)
{
    size_t i;

    if ((p_pool == NULL) || (p_handle == NULL) || (pp_mem == NULL)) {
        return ERR_NULL_PTR;
    }
    if ((size == 0U) || (size > MW_POOL_BLOCK_BYTES)) {
        return ERR_OUT_OF_RANGE;
    }

    for (i = 0U; i < MW_POOL_MAX_SLOTS; ++i) {
        if (p_pool->slots[i].used == 0U) {
            uint32_t generation = pool_next_generation(p_pool->slots[i].generation);

            p_pool->slots[i].generation = (uint16_t)generation;
            p_pool->slots[i].used = 1U;
            *p_handle = (generation << 16) | (uint32_t)(i + 1U);
            *pp_mem = &p_pool->slots[i].block;
            return ERR_OK;
        }
    }
    return ERR_NO_RESOURCE;
}

err_t mw_pool_free(mw_pool_t *p_pool, mw_pool_handle_t handle)
{
    uint32_t index;
    uint32_t generation;

    if (p_pool == NULL) {
        return ERR_NULL_PTR;
    }
    if (handle == MW_POOL_HANDLE_INVALID) {
        return ERR_INVALID_STATE;
    }

    index = (handle & 0xFFFFU) - 1U;
    generation = handle >> 16;
    if ((index >= MW_POOL_MAX_SLOTS) || (p_pool->slots[index].used == 0U) ||
        (p_pool->slots[index].generation != generation)) {
        return ERR_INVALID_STATE;
    }

    (void)memset(&p_pool->slots[index].block, 0, sizeof(p_pool->slots[index].block));
    p_pool->slots[index].used = 0U;
    p_pool->slots[index].generation = (uint16_t)pool_next_generation(generation);
    return ERR_OK;
}

void *mw_pool_get(mw_pool_t *p_pool, mw_pool_handle_t handle)
{
    uint32_t index;
    uint32_t generation;

    if ((p_pool == NULL) || (handle == MW_POOL_HANDLE_INVALID)) {
        return NULL;
    }

    index = (handle & 0xFFFFU) - 1U;
    generation = handle >> 16;
    if ((index >= MW_POOL_MAX_SLOTS) || (p_pool->slots[index].used == 0U) ||
        (p_pool->slots[index].generation != generation)) {
        return NULL;
    }
    return &p_pool->slots[index].block;
}
