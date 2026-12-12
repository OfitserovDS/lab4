#include "TertiaryBuddy.h"

enum { BUDDY_FREE, BUDDY_USED, BUDDY_SPLIT };

typedef struct TertiaryBuddyFit {
    unsigned m_iNode;
    unsigned m_nUnits;
    unsigned m_nSourceUnits;
} TertiaryBuddyFit;

static unsigned SplitParts(unsigned size, unsigned parts[3]) {
    /* Блоки в 1, 2 и 4 единицы остаются листьями. */
    if (size >= 8u && (size & (size - 1u)) == 0) {
        parts[0] = size / 2u;
        parts[1] = 3u * (size / 8u);
        parts[2] = size / 8u;
        return 3;
    }
    if (size % 3u == 0) {
        parts[1] = size / 3u;
        parts[0] = 2u * parts[1];
        return 2;
    }
    return 0;
}

static void InitNode(TertiaryBuddy* p_Buddy, unsigned index, unsigned parent,
                     unsigned offset, unsigned size) {
    TertiaryBuddyNode* p_Node = &p_Buddy->m_aNodes[index];
    unsigned parts[3];
    unsigned count = SplitParts(size, parts);
    unsigned i;

    p_Node->m_iOffset = (unsigned char)offset;
    p_Node->m_nUnits = (unsigned char)size;
    p_Node->m_iParent = (unsigned char)parent;
    p_Node->m_state = BUDDY_FREE;
    p_Node->m_nRequestedBytes = 0;
    p_Node->m_iFirstChild = (unsigned char)p_Buddy->m_nNodes;
    p_Node->m_nChildren = (unsigned char)count;
    p_Buddy->m_nNodes += count;
    for (i = 0; i < count; ++i) {
        InitNode(p_Buddy, p_Node->m_iFirstChild + i, index, offset, parts[i]);
        offset += parts[i];
    }
}

void TertiaryBuddy_Init(TertiaryBuddy* p_Buddy, void* p_Arena) {
    p_Buddy->m_pArena = (unsigned char*)p_Arena;
    p_Buddy->m_nNodes = 1;
    InitNode(p_Buddy, 0, 0, 0, TERTIARY_BUDDY_UNIT_COUNT);
}

static void FindFit(const TertiaryBuddy* p_Buddy, unsigned index, unsigned wanted,
                    unsigned sourceSize, TertiaryBuddyFit* p_Fit) {
    const TertiaryBuddyNode* p_Node = &p_Buddy->m_aNodes[index];
    unsigned i;
    unsigned child;

    if (p_Node->m_state == BUDDY_USED || p_Node->m_nUnits < wanted) {
        return;
    }
    if (p_Node->m_state == BUDDY_FREE) {
        /* При одинаковом результате выбираем меньший из уже свободных блоков. */
        if (sourceSize == 0) {
            sourceSize = p_Node->m_nUnits;
        }
        if (p_Node->m_nUnits < p_Fit->m_nUnits ||
            (p_Node->m_nUnits == p_Fit->m_nUnits && sourceSize < p_Fit->m_nSourceUnits)) {
            p_Fit->m_iNode = index;
            p_Fit->m_nUnits = p_Node->m_nUnits;
            p_Fit->m_nSourceUnits = sourceSize;
        }
    }
    if (p_Node->m_nUnits > wanted) {
        for (i = 0; i < p_Node->m_nChildren; ++i) {
            /* При разбиении свободного блока сначала проверяем меньшие ветви. */
            child = sourceSize != 0 ? p_Node->m_nChildren - 1u - i : i;
            FindFit(p_Buddy, p_Node->m_iFirstChild + child, wanted, sourceSize, p_Fit);
        }
    }
}

void* TertiaryBuddy_Alloc(TertiaryBuddy* p_Buddy, unsigned bytes, unsigned* p_BlockSize) {
    TertiaryBuddyFit fit = {0, TERTIARY_BUDDY_UNIT_COUNT + 1u, 0};
    TertiaryBuddyNode* p_Node;
    unsigned index;
    unsigned wanted;

    if (p_BlockSize != 0) {
        *p_BlockSize = 0;
    }
    if (p_Buddy->m_pArena == 0 || bytes == 0 || bytes > TERTIARY_BUDDY_ARENA_SIZE) {
        return 0;
    }
    wanted = (bytes + TERTIARY_BUDDY_UNIT_SIZE - 1u) / TERTIARY_BUDDY_UNIT_SIZE;
    FindFit(p_Buddy, 0, wanted, 0, &fit);
    if (fit.m_nSourceUnits == 0) {
        return 0;
    }

    p_Node = &p_Buddy->m_aNodes[fit.m_iNode];
    p_Node->m_state = BUDDY_USED;
    p_Node->m_nRequestedBytes = (unsigned short)bytes;
    index = fit.m_iNode;
    while (index != 0) {
        index = p_Buddy->m_aNodes[index].m_iParent;
        if (p_Buddy->m_aNodes[index].m_state == BUDDY_SPLIT) {
            break;
        }
        p_Buddy->m_aNodes[index].m_state = BUDDY_SPLIT;
    }
    if (p_BlockSize != 0) {
        *p_BlockSize = p_Node->m_nUnits * TERTIARY_BUDDY_UNIT_SIZE;
    }
    return p_Buddy->m_pArena + p_Node->m_iOffset * TERTIARY_BUDDY_UNIT_SIZE;
}

void* TertiaryBuddy_GetUsedBlock(const TertiaryBuddy* p_Buddy, unsigned index, unsigned* p_BlockSize) {
    const TertiaryBuddyNode* p_Node;

    if (p_Buddy->m_pArena == 0 || index >= p_Buddy->m_nNodes) {
        return 0;
    }
    p_Node = &p_Buddy->m_aNodes[index];
    if (p_Node->m_state != BUDDY_USED) {
        return 0;
    }
    if (p_BlockSize != 0) {
        *p_BlockSize = p_Node->m_nUnits * TERTIARY_BUDDY_UNIT_SIZE;
    }
    return p_Buddy->m_pArena + p_Node->m_iOffset * TERTIARY_BUDDY_UNIT_SIZE;
}

static unsigned FindUsed(const TertiaryBuddy* p_Buddy, const void* p_Block) {
    unsigned i;

    if (p_Block != 0 && p_Buddy->m_pArena != 0) {
        for (i = 0; i < p_Buddy->m_nNodes; ++i) {
            if (TertiaryBuddy_GetUsedBlock(p_Buddy, i, 0) == p_Block) {
                return i;
            }
        }
    }
    return p_Buddy->m_nNodes;
}

unsigned TertiaryBuddy_GetSize(const TertiaryBuddy* p_Buddy, const void* p_Block) {
    unsigned index = FindUsed(p_Buddy, p_Block);

    if (index == p_Buddy->m_nNodes) {
        return 0;
    }
    return p_Buddy->m_aNodes[index].m_nUnits * TERTIARY_BUDDY_UNIT_SIZE;
}

/* Возвращает исходный запрос также при необходимости переноса блока. */
int TertiaryBuddy_ResizeInPlace(TertiaryBuddy* p_Buddy, const void* p_Block, unsigned bytes,
                               unsigned* p_PreviousSize) {
    unsigned index = FindUsed(p_Buddy, p_Block);
    TertiaryBuddyNode* p_Node;

    *p_PreviousSize = 0;
    if (index == p_Buddy->m_nNodes) {
        return 0;
    }
    p_Node = &p_Buddy->m_aNodes[index];
    *p_PreviousSize = p_Node->m_nRequestedBytes;
    if (bytes == 0 || bytes > p_Node->m_nUnits * TERTIARY_BUDDY_UNIT_SIZE) {
        return 0;
    }
    p_Node->m_nRequestedBytes = (unsigned short)bytes;
    return 1;
}

int TertiaryBuddy_Free(TertiaryBuddy* p_Buddy, const void* p_Block) {
    unsigned index = FindUsed(p_Buddy, p_Block);
    TertiaryBuddyNode* p_Parent;
    unsigned i;

    if (index == p_Buddy->m_nNodes) {
        return -1;
    }
    p_Buddy->m_aNodes[index].m_state = BUDDY_FREE;
    p_Buddy->m_aNodes[index].m_nRequestedBytes = 0;
    /* Родитель свободен, когда свободны все его непосредственные потомки. */
    while (index != 0) {
        index = p_Buddy->m_aNodes[index].m_iParent;
        p_Parent = &p_Buddy->m_aNodes[index];
        for (i = 0; i < p_Parent->m_nChildren; ++i) {
            if (p_Buddy->m_aNodes[p_Parent->m_iFirstChild + i].m_state != BUDDY_FREE) {
                return 0;
            }
        }
        p_Parent->m_state = BUDDY_FREE;
    }
    return 0;
}

typedef struct TertiaryBuddyCount {
    unsigned m_nNodes;
    unsigned m_nUsedBlocks;
    unsigned m_nUsedBytes;
} TertiaryBuddyCount;

static int CheckNode(const TertiaryBuddy* p_Buddy, unsigned index, int active,
                     TertiaryBuddyCount* p_Count) {
    const TertiaryBuddyNode* p_Node = &p_Buddy->m_aNodes[index];
    const TertiaryBuddyNode* p_Child;
    unsigned parts[3];
    unsigned count = SplitParts(p_Node->m_nUnits, parts);
    unsigned offset = p_Node->m_iOffset;
    unsigned capacity = p_Node->m_nUnits * TERTIARY_BUDDY_UNIT_SIZE;
    unsigned child;
    unsigned i;
    int split = p_Node->m_state == BUDDY_SPLIT;
    int allFree = 1;

    if (p_Node->m_state > BUDDY_SPLIT || (!active && p_Node->m_state != BUDDY_FREE) ||
        p_Node->m_nChildren != count || p_Node->m_iFirstChild + count > p_Buddy->m_nNodes) {
        return 0;
    }
    ++p_Count->m_nNodes;
    if (p_Node->m_state == BUDDY_USED) {
        if (p_Node->m_nRequestedBytes == 0 || p_Node->m_nRequestedBytes > capacity) {
            return 0;
        }
        ++p_Count->m_nUsedBlocks;
        p_Count->m_nUsedBytes += capacity;
    }
    else if (p_Node->m_nRequestedBytes != 0) {
        return 0;
    }

    for (i = 0; i < count; ++i) {
        child = p_Node->m_iFirstChild + i;
        p_Child = &p_Buddy->m_aNodes[child];
        if (child <= index || p_Child->m_iParent != index || p_Child->m_iOffset != offset ||
            p_Child->m_nUnits != parts[i] || !CheckNode(p_Buddy, child, split, p_Count)) {
            return 0;
        }
        allFree = allFree && p_Child->m_state == BUDDY_FREE;
        offset += parts[i];
    }
    return !split || !allFree;
}

int TertiaryBuddy_Check(const TertiaryBuddy* p_Buddy, unsigned usedBlocks, unsigned usedBytes) {
    TertiaryBuddyCount count = {0, 0, 0};

    return p_Buddy != 0 && p_Buddy->m_pArena != 0 && p_Buddy->m_nNodes != 0 &&
           p_Buddy->m_nNodes <= TERTIARY_BUDDY_NODE_CAPACITY &&
           p_Buddy->m_aNodes[0].m_iParent == 0 && p_Buddy->m_aNodes[0].m_iOffset == 0 &&
           p_Buddy->m_aNodes[0].m_nUnits == TERTIARY_BUDDY_UNIT_COUNT &&
           CheckNode(p_Buddy, 0, 1, &count) && count.m_nNodes == p_Buddy->m_nNodes &&
           count.m_nUsedBlocks == usedBlocks && count.m_nUsedBytes == usedBytes;
}
