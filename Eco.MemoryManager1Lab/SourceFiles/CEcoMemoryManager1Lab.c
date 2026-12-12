/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab_623E1838
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов CEcoMemoryManager1Lab_623E1838
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IdEcoMemoryManager1.h"
#include "IEcoInterfaceBus1.h"
#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryAllocator1Lab.h"

/* Выделяем память под один экземпляр */
static CEcoMemoryManager1Lab_623E1838 g_xCEcoMemoryManager1Lab_623E1838 = {0};

static void deleteCEcoMemoryManager1Lab_623E1838(/* in */ CEcoMemoryManager1Lab_623E1838* pCMe);

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryManager1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    /* Проверка указателей */
    if (ppv == 0) {
        return ERR_ECO_POINTER;
    }
    *ppv = 0;
    if (me == 0 || riid == 0) {
        return ERR_ECO_POINTER;
    }

    if (IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoMemoryManager1)) {
        *ppv = &pCMe->m_pVTblIMgr;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1)) {
        *ppv = &pCMe->m_pVTblIMem;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }

    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_AddRef(/* in */ IEcoMemoryManager1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    /* Проверка указателя */
    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryManager1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_Release(/* in */ IEcoMemoryManager1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;
    uint32_t count;

    if (me == 0) {
        return (uint32_t)-1;
    }

    count = (uint32_t)atomicdecrement_int32_t(&pCMe->m_cRef);
    if (count == 0) {
        deleteCEcoMemoryManager1Lab_623E1838(pCMe);
    }
    return count;
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_Init(/* in */ IEcoMemoryManager1Ptr_t me, /* in */ voidptr_t startAddress, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;

    if (me == 0 || startAddress == 0) {
        return ERR_ECO_POINTER;
    }
    if (size != TERTIARY_BUDDY_ARENA_SIZE ||
        (uint64_t)startAddress % TERTIARY_BUDDY_UNIT_SIZE != 0 || pCMe->m_iBlockNum != 0) {
        return ERR_ECO_INVALIDARG;
    }
    TertiaryBuddy_Init(&pCMe->m_xBuddy, startAddress);
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция get_Status
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static bool_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_get_Status(/* in */ IEcoMemoryManager1Ptr_t me, /* in | out */ ECOMEMORYMANAGER1STATUS* status) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;
    uint64_t address = 0;

    if (status == 0) {
        return 0;
    }
    if (me != 0) {
        address = (uint64_t)pCMe->m_xBuddy.m_pArena;
    }
    status->lowAddr = (uint32_t)address;
    status->highAddr = (uint32_t)(address >> 32);
    status->totalSize = 0;
    status->freeSize = 0;
    status->usedBlocks = 0;
    if (address == 0 || !TertiaryBuddy_Check(&pCMe->m_xBuddy, pCMe->m_iBlockNum, pCMe->m_iAllocSize)) {
        return 0;
    }
    status->totalSize = TERTIARY_BUDDY_ARENA_SIZE;
    status->freeSize = status->totalSize - pCMe->m_iAllocSize;
    status->usedBlocks = pCMe->m_iBlockNum;
    return 1;
}

/*
 *
 * <сводка>
 *   Функция get_UsedBlocks
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
static bool_t ECOCALLMETHOD CEcoMemoryManager1Lab_623E1838_get_UsedBlocks(/* in */ IEcoMemoryManager1Ptr_t me, /* in | out */ ECOMEMORYMANAGER1BLOCK* blocks, /* in | out */ uint32_t* sizeInBlocks) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)me;
    uint32_t capacity;
    unsigned i;
    unsigned size;
    uint64_t address;

    if (sizeInBlocks == 0) {
        return 0;
    }
    if (me == 0 || pCMe->m_xBuddy.m_pArena == 0) {
        *sizeInBlocks = 0;
        return 0;
    }
    if (blocks == 0) {
        *sizeInBlocks = pCMe->m_iBlockNum;
        return 1;
    }
    capacity = *sizeInBlocks;
    *sizeInBlocks = pCMe->m_iBlockNum;
    if (capacity < *sizeInBlocks) {
        return 0;
    }
    for (i = 0; i < pCMe->m_xBuddy.m_nNodes; ++i) {
        address = (uint64_t)TertiaryBuddy_GetUsedBlock(&pCMe->m_xBuddy, i, &size);
        if (address != 0) {
            blocks->lowAddr = (uint32_t)address;
            blocks->highAddr = (uint32_t)(address >> 32);
            blocks->size = (uint32_t)size;
            ++blocks;
        }
    }
    return 1;
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция инициализации экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(/* in */ voidptr_t pv, /* in */ voidptr_t pSystem) {
    (void)pSystem;
    return pv != 0 ? ERR_ECO_SUCCESS : ERR_ECO_POINTER;
}

/* Create Virtual Table */
static IEcoMemoryManager1VTbl g_x00000000000000000000B00000000101VTbl_623E1838 = {
    CEcoMemoryManager1Lab_623E1838_QueryInterface,
    CEcoMemoryManager1Lab_623E1838_AddRef,
    CEcoMemoryManager1Lab_623E1838_Release,
    CEcoMemoryManager1Lab_623E1838_Init,
    CEcoMemoryManager1Lab_623E1838_get_Status,
    CEcoMemoryManager1Lab_623E1838_get_UsedBlocks
};

/* Create Virtual Table */
static IEcoMemoryAllocator1VTbl g_x00000000000000000000B00000000102VTbl_623E1838 = {
    CEcoMemoryAllocator1Lab_623E1838_QueryInterface,
    CEcoMemoryAllocator1Lab_623E1838_AddRef,
    CEcoMemoryAllocator1Lab_623E1838_Release,
    CEcoMemoryAllocator1Lab_623E1838_Alloc,
    CEcoMemoryAllocator1Lab_623E1838_Free,
    CEcoMemoryAllocator1Lab_623E1838_Realloc,
    CEcoMemoryAllocator1Lab_623E1838_Copy,
    CEcoMemoryAllocator1Lab_623E1838_Fill,
    CEcoMemoryAllocator1Lab_623E1838_Compare,
    CEcoMemoryAllocator1Lab_623E1838_RetrieveSize
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция создания экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(/* in */ voidptr_t pSystem, /* in */ voidptr_t pOuter, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = &g_xCEcoMemoryManager1Lab_623E1838;
    IEcoUnknown* pIUnkSystem = pSystem;
    IEcoInterfaceBus1* pIBus;
    voidptr_t pInterface = 0;
    int16_t result;

    if (ppv == 0) {
        return ERR_ECO_POINTER;
    }
    *ppv = 0;
    if (pIUnkSystem == 0) {
        return ERR_ECO_POINTER;
    }
    if (pOuter != 0) {
        return ERR_ECO_NOAGGREGATION;
    }
    if (pCMe->m_cRef != 0) {
        atomicincrement_int32_t(&pCMe->m_cRef);
        *ppv = &pCMe->m_pVTblIMgr;
        return ERR_ECO_SUCCESS;
    }

    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &IID_IEcoInterfaceBus1, &pInterface);
    if (result != ERR_ECO_SUCCESS || pInterface == 0) {
        return result != ERR_ECO_SUCCESS ? result : ERR_ECO_POINTER;
    }
    pIBus = pInterface;
    pInterface = 0;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
                                         &IID_IEcoMemoryAllocator1, &pInterface);
    pIBus->pVTbl->Release(pIBus);
    if (result != ERR_ECO_SUCCESS || pInterface == 0) {
        return result != ERR_ECO_SUCCESS ? result : ERR_ECO_POINTER;
    }

    pCMe->m_pIMem = pInterface;
    pCMe->m_pVTblIMgr = &g_x00000000000000000000B00000000101VTbl_623E1838;
    pCMe->m_pVTblIMem = &g_x00000000000000000000B00000000102VTbl_623E1838;
    pCMe->m_cRef = 1;
    *ppv = &pCMe->m_pVTblIMgr;
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция Delete
 * </сводка>
 *
 * <описание>
 *   Функция освобождения экземпляра
 * </описание>
 *
 */
static void deleteCEcoMemoryManager1Lab_623E1838(/* in */ CEcoMemoryManager1Lab_623E1838* pCMe) {
    pCMe->m_xBuddy.m_pArena = 0;
    pCMe->m_iBlockNum = 0;
    pCMe->m_iAllocSize = 0;
    pCMe->m_pIMem->pVTbl->Release(pCMe->m_pIMem);
    pCMe->m_pIMem = 0;
}
