// Function: je_game_00477b00
// Address:  0x00477b00 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:23.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00477b00
/*
 * Notes:
 * Purpose: CPathSmoother::sub_00477b00 performs post-search path smoothing/pruning on a singly-linked list of path nodes stored in a PathQuery object. If smoothing is enabled (query+0x28 != 0), it discards the first node in the path list (typically the starting waypoint), returns it to the pathfinder's node pool, and then walks successive triples (prev, curr, curr->next). For each intermediate node curr with a valid successor, it invokes this->CanBypassNode(prev, curr->next, query) (je_game_00477a00, __thiscall, 3 stack args). When bypass succeeds (non-zero int return), curr is unlinked (prev->next = curr->next) and recycled to the pool while prev stays fixed to allow further greedy pruning; otherwise prev advances to curr.
 * 
 * Struct Offsets:
 * - CPathSmoother (this, ecx/ebx): +0x00 PathNodePool* m_pool.
 * - PathQuery (arg0, [esp+0x4]): +0x08 PathList* pathList; +0x28 int32_t enableSmoothing.
 * - PathList: +0x00 PathNode* head.
 * - PathNode: +0x00 uint32_t field_00; +0x04 PathNode* prev (zeroed on free); +0x08 PathNode* next (also used as free-list link).
 * - PathNodePool: +0x08 PathNode* freeList; +0x0C int32_t activeCount (decremented by 1 on free).
 * 
 * ABI & Codegen Rationale: Non-static __thiscall method with 1 stack parameter (ret 0x4) and no local destructors, so /EHsc omits SEH setup. Keeping newHead as a distinct immutable local from the mutable loop variable prev causes MSVC .NET 2003 (cl 13.10.3077) to hold newHead in edx across the inlined FreeNode(head) call and lazily save/load edi right before loop entry. Saving next = curr->next after prev->next = curr->next and before FreeNode(curr) reproduces the alias-forced reload into ecx and keeps esi as the freed node. Using while (curr != 0 && curr->next != 0) matches the 16-byte loop-aligned top test and bottom curr!=0 backedge.
 * 
 * Edge Cases: Returns immediately without modifying the list if query->enableSmoothing == 0 or if the path has only one node (head->next == 0). Stops cleanly when only one node remains after popping the head (newHead->next == 0) or upon reaching the terminal waypoint (curr->next == 0). Every unlinked node has offset +0x4 cleared to 0, is pushed onto m_pool->freeList, and decrements m_pool->activeCount.
 */

#include "je_common.h"

struct PathNode {
    uint32_t field_00;
    PathNode* prev;
    PathNode* next;
};

struct PathList {
    PathNode* head;
};

struct PathNodePool {
    uint32_t field_00;
    uint32_t field_04;
    PathNode* freeList;
    int32_t activeCount;

    void FreeNode(PathNode* node) {
        node->prev = 0;
        node->next = freeList;
        activeCount--;
        freeList = node;
    }
};

struct PathQuery {
    uint8_t pad_00[0x8];
    PathList* pathList;
    uint8_t pad_0c[0x1c];
    int32_t enableSmoothing;
};

class CPathSmoother {
public:
    PathNodePool* m_pool;

    int CanBypassNode(PathNode* prev, PathNode* next, PathQuery* query);
    void sub_00477b00(PathQuery* query);
};

void CPathSmoother::sub_00477b00(PathQuery* query) {
    if (query->enableSmoothing == 0) {
        return;
    }
    PathList* list = query->pathList;
    PathNode* head = list->head;
    PathNode* newHead = head->next;
    if (newHead == 0) {
        return;
    }
    list->head = newHead;
    m_pool->FreeNode(head);

    PathNode* curr = newHead->next;
    PathNode* prev = newHead;
    while (curr != 0 && curr->next != 0) {
        if (CanBypassNode(prev, curr->next, query)) {
            prev->next = curr->next;
            PathNode* next = curr->next;
            m_pool->FreeNode(curr);
            curr = next;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}
