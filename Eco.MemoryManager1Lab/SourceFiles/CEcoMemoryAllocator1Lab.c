/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryAllocator1Lab.h"

static CEcoMemoryManager1Lab_623E1838* GetManager(IEcoMemoryAllocator1Ptr_t me) {
    if (me == 0) {
        return 0;
    }
    return (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
}


/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0) {
        if (ppv != 0) {
            *ppv = 0;
        }
        return ERR_ECO_POINTER;
    }
    return pCMe->m_pVTblIMgr->QueryInterface((IEcoMemoryManager1*)pCMe, riid, ppv);
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0) {
        return (uint32_t)-1;
    }
    return pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0) {
        return (uint32_t)-1;
    }
    return pCMe->m_pVTblIMgr->Release((IEcoMemoryManager1*)pCMe);
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);
    voidptr_t block;
    unsigned blockSize;

    if (pCMe == 0) {
        return 0;
    }
    block = TertiaryBuddy_Alloc(&pCMe->m_xBuddy, size, &blockSize);
    if (block != 0) {
        pCMe->m_iAllocSize += blockSize;
        ++pCMe->m_iBlockNum;
    }
    return block;
}

/*
 *
 * <сводка>
 *   Функция Free
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);
    unsigned blockSize;

    if (pCMe == 0) {
        return;
    }
    blockSize = TertiaryBuddy_GetSize(&pCMe->m_xBuddy, pv);
    if (blockSize != 0) {
        TertiaryBuddy_Free(&pCMe->m_xBuddy, pv);
        pCMe->m_iAllocSize -= blockSize;
        --pCMe->m_iBlockNum;
    }
}

/*
 *
 * <сводка>
 *   Функция Realloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);
    voidptr_t block;
    unsigned oldRequested;

    if (pCMe == 0) {
        return 0;
    }
    if (pv == 0) {
        return CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
    }
    if (size == 0) {
        CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
        return 0;
    }
    if (TertiaryBuddy_ResizeInPlace(&pCMe->m_xBuddy, pv, size, &oldRequested)) {
        return pv;
    }
    if (oldRequested == 0) {
        return 0;
    }
    block = CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
    if (block != 0) {
        pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, block, pv, oldRequested);
        CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
    }
    return block;
}

/*
 *
 * <сводка>
 *   Функция Copy
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0 || pvDst == 0 || pvSrc == 0) {
        return 0;
    }
    return pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pvDst, pvSrc, size);
}

/*
 *
 * <сводка>
 *   Функция Fill
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0 || pvDst == 0) {
        return 0;
    }
    return pCMe->m_pIMem->pVTbl->Fill(pCMe->m_pIMem, pvDst, Fill, size);
}

/*
 *
 * <сводка>
 *   Функция Compare
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0 || pv1 == 0 || pv2 == 0) {
        return ERR_ECO_POINTER;
    }
    return pCMe->m_pIMem->pVTbl->Compare(pCMe->m_pIMem, pv1, pv2, size);
}

/* Возвращает полный размер выделенного блока. */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_RetrieveSize(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = GetManager(me);

    if (pCMe == 0) {
        return 0;
    }
    return TertiaryBuddy_GetSize(&pCMe->m_xBuddy, pv);
}
