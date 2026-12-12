/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   MySimpleEcoOS
 * </сводка>
 *
 * <описание>
 *   Точка входа лабораторной работы по управлению памятью.
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 */

#include "IdEcoInterfaceBus1.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IdEcoVFB1.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IEcoVBIOS1Video.h"

extern char_t __heap_start__;

int16_t EcoMemoryUnitTest(/* in */ IEcoInterfaceBus1* pIBus, /* in */ IEcoVBIOS1Video* pIVideo);

static void SetScreenResolution(/* in */ IEcoIPCCMailbox1* pIMailbox, /* in */ uint32_t width, /* in */ uint32_t height) {
    uint32_t buffer[5] = {0};

    pIMailbox->pVTbl->ProcessingByArgs(pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, buffer, 5,
        ECO_MB_CHANNEL_PROPERTY_SET_PHYSICAL_WIDTH_HEIGHT, 8, 8, width, height);
    pIMailbox->pVTbl->ProcessingByArgs(pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, buffer, 5,
        ECO_MB_CHANNEL_PROPERTY_SET_VIRTUAL_WIDTH_HEIGHT, 8, 8, width, height);
}

/*
 * <сводка>Точка входа EcoMain</сводка>
 * <описание>Инициализация шины Eco и запуск тестов выделения памяти.</описание>
 */
int16_t EcoMain(/* in */ IEcoUnknown* pIUnk) {
    IEcoInterfaceBus1* pIBus = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    IEcoIPCCMailbox1* pIMailbox = 0;
    IEcoVFB1* pIVFB = 0;
    IEcoVBIOS1Video* pIVideo = 0;
    ECO_VFB_1_SCREEN_MODE screen = {0};
    int16_t result = -1;

    (void)pIUnk;
    if (GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(
        GetIEcoComponentFactoryPtr_00000000000000000000000042757331,
        0, 0, &IID_IEcoInterfaceBus1, (void**)&pIBus) != 0 || pIBus == 0) {
        return result;
    }

    if (pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31) != 0 ||
        pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838) != 0 ||
        pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302) != 0) {
        goto Release;
    }

    /* Шина и драйверы используют штатный аллокатор. */
    if (pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt) != 0 || pIMemExt == 0) {
        goto Release;
    }
    pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1);
    pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    if (pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryManager1, (void**)&pIMemMgr) != 0 || pIMemMgr == 0 ||
        pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000) != 0) {
        goto Release;
    }

    if (pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188) == 0 &&
        pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoIPCCMailbox1, 0,
        &IID_IEcoIPCCMailbox1, (void**)&pIMailbox) == 0 && pIMailbox != 0 &&
        pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0,
        &IID_IEcoVFB1, (void**)&pIVFB) == 0 && pIVFB != 0) {
        SetScreenResolution(pIMailbox, 640, 480);
        if (pIVFB->pVTbl->get_Mode(pIVFB, &screen) == 0 &&
            pIVFB->pVTbl->Create(pIVFB, 0, 0, screen.Width, screen.Height) == 0) {
            pIVFB->pVTbl->QueryInterface(pIVFB, &IID_IEcoVBIOS1Video, (void**)&pIVideo);
        }
    }

    result = EcoMemoryUnitTest(pIBus, pIVideo);

Release:
    if (pIVideo != 0) {
        pIVideo->pVTbl->Release(pIVideo);
    }
    if (pIVFB != 0) {
        pIVFB->pVTbl->Release(pIVFB);
    }
    if (pIMailbox != 0) {
        pIMailbox->pVTbl->Release(pIMailbox);
    }
    if (pIMemMgr != 0) {
        pIMemMgr->pVTbl->Release(pIMemMgr);
    }
    if (pIMemExt != 0) {
        pIMemExt->pVTbl->Release(pIMemExt);
    }
    pIBus->pVTbl->Release(pIBus);
    return result;
}
