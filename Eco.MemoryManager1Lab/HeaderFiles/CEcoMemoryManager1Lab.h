/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию компонента CEcoMemoryManager1Lab
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#ifndef __C_ECO_MEMORY_MANAGER_1_LAB_H__
#define __C_ECO_MEMORY_MANAGER_1_LAB_H__

#include "IEcoMemoryManager1.h"
#include "TertiaryBuddy.h"

typedef struct CEcoMemoryManager1Lab_623E1838 {

    /* Таблица функций интерфейса IEcoMemoryManager1 */
    IEcoMemoryManager1VTbl* m_pVTblIMgr;

    /* Таблица функций интерфейса IEcoMemoryAllocator1 */
    IEcoMemoryAllocator1VTbl* m_pVTblIMem;

    /* Счетчик ссылок */
    uint32_t m_cRef;

    /* Штатный аллокатор для операций над содержимым блоков */
    IEcoMemoryAllocator1* m_pIMem;

    /* Данные экземпляра */
    uint32_t m_iBlockNum;
    uint32_t m_iAllocSize;
    TertiaryBuddy m_xBuddy;

} CEcoMemoryManager1Lab_623E1838, *CEcoMemoryManager1Lab_623E1838Ptr;

/* Обратные вызовы CreateInstance и InitInstance фабрики Eco. */
int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(/* in */ voidptr_t pSystem, /* in */ voidptr_t pOuter, /* out */ voidptr_t* ppv);
int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(/* in */ voidptr_t pv, /* in */ voidptr_t pSystem);

#endif /* __C_ECO_MEMORY_MANAGER_1_LAB_H__ */
