/* Проверка третичной системы друзей в Eco OS. */

#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IEcoVBIOS1Video.h"

#define TEST_ARENA_SIZE 4096u
#define TEST_ALIGNMENT 64u

static uint8_t g_TestMemory[TEST_ARENA_SIZE + TEST_ALIGNMENT - 1];

static void WriteText(IEcoVBIOS1Video* pIVideo, uint8_t column, uint8_t row, uint8_t color, char_t* text) {
    uint16_t length = 0;

    if (pIVideo != 0) {
        while (text[length] != 0) {
            ++length;
        }
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, column, row, color, text, length);
    }
}

static int16_t Check(IEcoVBIOS1Video* pIVideo, uint8_t row, char_t* test, bool_t passed) {
    if (passed) {
        WriteText(pIVideo, 0, row, CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN, "PASS ");
    }
    else {
        WriteText(pIVideo, 0, row, CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED, "FAIL ");
    }
    WriteText(pIVideo, 5, row, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, test);
    return passed ? 0 : -1;
}

static bool_t Rejects(IEcoMemoryAllocator1* pIMem, uint32_t size) {
    voidptr_t block = pIMem->pVTbl->Alloc(pIMem, size);

    if (block == 0) {
        return 1;
    }
    pIMem->pVTbl->Free(pIMem, block);
    return 0;
}

static bool_t SmallBlocks(IEcoMemoryManager1* pIMgr, IEcoMemoryAllocator1* pIMem) {
    enum { BLOCK_COUNT = 28 };
    ECOMEMORYMANAGER1STATUS status;
    voidptr_t blocks[BLOCK_COUNT];
    voidptr_t whole;
    unsigned count = 0;
    unsigned sizeCounts[5] = {0};
    uint32_t size;
    bool_t passed;

    while (count < BLOCK_COUNT) {
        blocks[count] = pIMem->pVTbl->Alloc(pIMem, 1);
        if (blocks[count] == 0) {
            break;
        }
        size = pIMem->pVTbl->RetrieveSize(pIMem, blocks[count]);
        if (size <= 256 && size % 64 == 0) {
            ++sizeCounts[size / 64];
        }
        ++count;
    }
    /* Листья дерева на 64 единицы по схеме из лекции. */
    passed = sizeCounts[1] == 10 && sizeCounts[2] == 9 && sizeCounts[4] == 9 && Rejects(pIMem, 1) &&
             pIMgr->pVTbl->get_Status(pIMgr, &status) && status.usedBlocks == BLOCK_COUNT && status.freeSize == 0;
    while (count != 0) {
        pIMem->pVTbl->Free(pIMem, blocks[--count]);
    }
    whole = pIMem->pVTbl->Alloc(pIMem, TEST_ARENA_SIZE);
    passed = passed && whole != 0;
    pIMem->pVTbl->Free(pIMem, whole);
    return passed && pIMgr->pVTbl->get_Status(pIMgr, &status) &&
           status.usedBlocks == 0 && status.freeSize == TEST_ARENA_SIZE;
}

/* Проверяем содержимое после Realloc, пока исходные байты доступны. */
static bool_t HasPattern(const uint8_t* block, unsigned size) {
    unsigned i;

    for (i = 0; i < size; ++i) {
        if (block[i] != (uint8_t)(i + 1u)) {
            return 0;
        }
    }
    return 1;
}

static bool_t HasUsage(IEcoMemoryManager1* pIMgr, uint32_t count, uint32_t bytes) {
    ECOMEMORYMANAGER1STATUS status;

    return pIMgr->pVTbl->get_Status(pIMgr, &status) && status.totalSize == TEST_ARENA_SIZE &&
           status.usedBlocks == count && status.freeSize == TEST_ARENA_SIZE - bytes;
}

static bool_t UsedBlocksFit(IEcoMemoryManager1* pIMgr, const uint8_t* arena) {
    ECOMEMORYMANAGER1STATUS status;
    ECOMEMORYMANAGER1BLOCK blocks[2] = {{0}};
    uint32_t count = 2;
    uint64_t start = (uint64_t)arena;
    uint64_t end = start + TEST_ARENA_SIZE;
    uint64_t address[2];
    unsigned i;

    if (!pIMgr->pVTbl->get_Status(pIMgr, &status) || status.totalSize != TEST_ARENA_SIZE ||
        status.usedBlocks != 2 || !pIMgr->pVTbl->get_UsedBlocks(pIMgr, blocks, &count) || count != 2) {
        return 0;
    }
    for (i = 0; i < 2; ++i) {
        address[i] = ((uint64_t)blocks[i].highAddr << 32) | blocks[i].lowAddr;
        if (address[i] < start || address[i] >= end || (address[i] - start) % TEST_ALIGNMENT != 0 ||
            blocks[i].size == 0 || blocks[i].size % TEST_ALIGNMENT != 0 || blocks[i].size > end - address[i]) {
            return 0;
        }
    }
    return status.freeSize == TEST_ARENA_SIZE - blocks[0].size - blocks[1].size &&
           (address[0] + blocks[0].size <= address[1] || address[1] + blocks[1].size <= address[0]);
}

static int16_t CheckRealloc(IEcoMemoryManager1* pIMgr, IEcoMemoryAllocator1* pIMem,
                            IEcoVBIOS1Video* pIVideo, const uint8_t* arena) {
    uint8_t* block = pIMem->pVTbl->Realloc(pIMem, 0, 17);
    uint8_t* next = 0;
    voidptr_t guard = 0;
    unsigned i;
    bool_t passed = block != 0 && pIMem->pVTbl->RetrieveSize(pIMem, block) == 64 && HasUsage(pIMgr, 1, 64);
    bool_t integrity = 0;
    int16_t failures;

    if (passed) {
        for (i = 0; i < 17; ++i) {
            block[i] = (uint8_t)(i + 1u);
        }
        next = pIMem->pVTbl->Realloc(pIMem, block, 33);
        passed = next == block && HasPattern(block, 17) && HasUsage(pIMgr, 1, 64);
    }
    failures = Check(pIVideo, 13, "Realloc NULL and keep same block", passed);

    if (passed) {
        for (i = 17; i < 33; ++i) {
            block[i] = (uint8_t)(i + 1u);
        }
        next = pIMem->pVTbl->Realloc(pIMem, block, 100);
        passed = next != 0 && next != block && pIMem->pVTbl->RetrieveSize(pIMem, next) == 128 &&
                 pIMem->pVTbl->RetrieveSize(pIMem, block) == 0 && HasPattern(next, 33) && HasUsage(pIMgr, 1, 128);
    }
    if (next != 0) {
        block = next;
    }
    if (passed) {
        guard = pIMem->pVTbl->Alloc(pIMem, 512);
        if (guard != 0) {
            integrity = UsedBlocksFit(pIMgr, arena);
            next = pIMem->pVTbl->Realloc(pIMem, block, TEST_ARENA_SIZE);
            passed = next == 0 && pIMem->pVTbl->RetrieveSize(pIMem, block) == 128 &&
                     HasPattern(block, 33) && HasUsage(pIMgr, 2, 128 + 512);
            if (next != 0) {
                block = next;
            }
            next = pIMem->pVTbl->Realloc(pIMem, block, 0);
            passed = passed && next == 0 && pIMem->pVTbl->RetrieveSize(pIMem, block) == 0 && HasUsage(pIMgr, 1, 512);
            if (next != 0) {
                block = next;
            }
        }
        else {
            passed = 0;
        }
    }
    pIMem->pVTbl->Free(pIMem, block);
    pIMem->pVTbl->Free(pIMem, guard);
    failures += Check(pIVideo, 14, "Realloc move, failure and release", passed);
    failures += Check(pIVideo, 15, "Check block ranges and arena status", integrity && HasUsage(pIMgr, 0, 0));
    return failures;
}

/* Проверяет аллокатор на отдельной арене, чтобы не менять память самой Eco OS. */
int16_t EcoMemoryUnitTest(IEcoInterfaceBus1* pIBus, IEcoVBIOS1Video* pIVideo) {
    IEcoMemoryManager1* pIMgr = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    ECOMEMORYMANAGER1STATUS status;
    ECOMEMORYMANAGER1BLOCK used;
    uint32_t usedCount = 1;
    uint8_t* arena = (uint8_t*)(((uint64_t)g_TestMemory + TEST_ALIGNMENT - 1) &
                              ~((uint64_t)TEST_ALIGNMENT - 1));
    uint8_t* rounded;
    uint8_t* large;
    uint8_t* middle;
    uint8_t* tail;
    uint8_t* half;
    uint8_t* quarter;
    uint8_t* whole;
    bool_t passed;
    bool_t exhausted;
    int16_t failures = 0;

    WriteText(pIVideo, 0, 3, CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW, "Lab 4. Tertiary buddy system");
    if (pIBus == 0 || pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1Lab, 0,
                                                  &IID_IEcoMemoryManager1, (voidptr_t*)&pIMgr) != 0 ||
        pIMgr == 0 || pIMgr->pVTbl->Init(pIMgr, arena, TEST_ARENA_SIZE) != 0 ||
        pIMgr->pVTbl->QueryInterface(pIMgr, &IID_IEcoMemoryAllocator1, (voidptr_t*)&pIMem) != 0 ||
        pIMem == 0) {
        failures = Check(pIVideo, 5, "Initialize 4096-byte arena", 0);
        goto cleanup;
    }

    rounded = pIMem->pVTbl->Alloc(pIMem, 600);
    passed = rounded != 0 && pIMem->pVTbl->RetrieveSize(pIMem, rounded) == 768 &&
             pIMgr->pVTbl->get_UsedBlocks(pIMgr, &used, &usedCount) && usedCount == 1 &&
             used.lowAddr == (uint32_t)(uint64_t)rounded && used.size == 768 &&
             pIMgr->pVTbl->get_Status(pIMgr, &status) && status.usedBlocks == 1 && status.freeSize == 3328;
    failures += Check(pIVideo, 5, "Round 600 to 768 bytes", passed);
    pIMem->pVTbl->Free(pIMem, rounded);

    middle = pIMem->pVTbl->Alloc(pIMem, 1500);
    large = pIMem->pVTbl->Alloc(pIMem, 2000);
    tail = pIMem->pVTbl->Alloc(pIMem, 500);
    passed = large == arena && middle == arena + 2048 && tail == arena + 3584 &&
             pIMem->pVTbl->RetrieveSize(pIMem, large) == 2048 &&
             pIMem->pVTbl->RetrieveSize(pIMem, middle) == 1536 &&
             pIMem->pVTbl->RetrieveSize(pIMem, tail) == 512;
    failures += Check(pIVideo, 6, "Split 4096 into 2048 + 1536 + 512", passed);

    if (passed) {
        large[1999] = 0x11;
        middle[1499] = 0x22;
        tail[499] = 0x33;
        passed = large[1999] == 0x11 && middle[1499] == 0x22 && tail[499] == 0x33;
    }
    failures += Check(pIVideo, 7, "Write to three separate blocks", passed);
    exhausted = Rejects(pIMem, 1);

    pIMem->pVTbl->Free(pIMem, middle);
    half = pIMem->pVTbl->Alloc(pIMem, 1000);
    quarter = pIMem->pVTbl->Alloc(pIMem, 500);
    passed = half == arena + 2048 && quarter == arena + 3072 &&
             pIMem->pVTbl->RetrieveSize(pIMem, half) == 1024 &&
             pIMem->pVTbl->RetrieveSize(pIMem, quarter) == 512;
    pIMem->pVTbl->Free(pIMem, half);
    passed = Rejects(pIMem, 1500) && passed;
    pIMem->pVTbl->Free(pIMem, quarter);
    middle = pIMem->pVTbl->Alloc(pIMem, 1500);
    failures += Check(pIVideo, 8, "Split and merge 1024 + 512", passed && middle == arena + 2048);

    pIMem->pVTbl->Free(pIMem, large);
    pIMem->pVTbl->Free(pIMem, middle);
    passed = Rejects(pIMem, TEST_ARENA_SIZE);
    pIMem->pVTbl->Free(pIMem, tail);
    whole = pIMem->pVTbl->Alloc(pIMem, TEST_ARENA_SIZE);
    failures += Check(pIVideo, 9, "Merge 2048 + 1536 + 512 into 4096", passed && whole == arena);
    pIMem->pVTbl->Free(pIMem, whole);

    passed = pIMgr->pVTbl->get_Status(pIMgr, &status) && status.totalSize == TEST_ARENA_SIZE &&
             status.freeSize == TEST_ARENA_SIZE && status.usedBlocks == 0;
    failures += Check(pIVideo, 10, "Reject invalid requests; restore arena",
                      exhausted && Rejects(pIMem, 0) && Rejects(pIMem, TEST_ARENA_SIZE + 1) && passed);

    half = pIMem->pVTbl->Alloc(pIMem, 1024);
    large = pIMem->pVTbl->Alloc(pIMem, 2048);
    passed = half == arena + 2048 && large == arena && pIMem->pVTbl->RetrieveSize(pIMem, half) == 1024 &&
             pIMem->pVTbl->RetrieveSize(pIMem, large) == 2048;
    failures += Check(pIVideo, 11, "Take 1024 from 1536, preserve 2048", passed);
    pIMem->pVTbl->Free(pIMem, half);
    pIMem->pVTbl->Free(pIMem, large);
    failures += Check(pIVideo, 12, "Keep 28 blocks of 64, 128 and 256 bytes", SmallBlocks(pIMgr, pIMem));
    failures += CheckRealloc(pIMgr, pIMem, pIVideo, arena);

cleanup:
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }
    if (pIMgr != 0) {
        pIMgr->pVTbl->Release(pIMgr);
    }
    return Check(pIVideo, 17, "Lab 4 result", failures == 0);
}
