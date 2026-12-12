#ifndef TERTIARY_BUDDY_H
#define TERTIARY_BUDDY_H

#define TERTIARY_BUDDY_UNIT_SIZE 64u
#define TERTIARY_BUDDY_UNIT_COUNT 64u
#define TERTIARY_BUDDY_ARENA_SIZE (TERTIARY_BUDDY_UNIT_SIZE * TERTIARY_BUDDY_UNIT_COUNT)
#define TERTIARY_BUDDY_NODE_CAPACITY (2u * TERTIARY_BUDDY_UNIT_COUNT - 1u)

typedef struct TertiaryBuddyNode {
    unsigned char m_iOffset;
    unsigned char m_nUnits;
    unsigned char m_iParent;
    unsigned char m_iFirstChild;
    unsigned char m_nChildren;
    unsigned char m_state;
    unsigned short m_nRequestedBytes;
} TertiaryBuddyNode;

typedef struct TertiaryBuddy {
    unsigned char* m_pArena;
    unsigned m_nNodes;
    TertiaryBuddyNode m_aNodes[TERTIARY_BUDDY_NODE_CAPACITY];
} TertiaryBuddy;

void TertiaryBuddy_Init(/* in, out */ TertiaryBuddy* p_Buddy, /* in */ void* p_Arena);
void* TertiaryBuddy_Alloc(/* in, out */ TertiaryBuddy* p_Buddy, /* in */ unsigned bytes, /* out */ unsigned* p_BlockSize);
int TertiaryBuddy_Free(/* in, out */ TertiaryBuddy* p_Buddy, /* in */ const void* p_Block);
unsigned TertiaryBuddy_GetSize(/* in */ const TertiaryBuddy* p_Buddy, /* in */ const void* p_Block);
void* TertiaryBuddy_GetUsedBlock(/* in */ const TertiaryBuddy* p_Buddy, /* in */ unsigned index, /* out */ unsigned* p_BlockSize);
int TertiaryBuddy_ResizeInPlace(/* in, out */ TertiaryBuddy* p_Buddy, /* in */ const void* p_Block,
                               /* in */ unsigned bytes, /* out */ unsigned* p_PreviousSize);
int TertiaryBuddy_Check(/* in */ const TertiaryBuddy* p_Buddy, /* in */ unsigned usedBlocks,
                        /* in */ unsigned usedBytes);

#endif
