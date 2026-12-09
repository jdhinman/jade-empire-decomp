// Function: je_ai_00476970
// Address:  0x00476970 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:53:38.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476970
/*
 * Notes:
 * FloodList::Insert is the pending-list inserter used by the Jade Empire AI walkmesh path search (AI_Pathing_WalkMesh TU, ret 0xc thiscall with three stack args). Layout: this+0x04 is the walkmesh container whose +0x14 field holds the byte offset of the per-node cost byte inside each node object; this+0x08 is the pending-entry array of 8-byte records (int32 node pointer at +0, uint8 cost at +4, three padding bytes); this+0x10 is the entry count. Node cost bytes use 0xfd for queued/blocked and 0xfc for saturated, so any stored value >= 0xfd tells the search the node is already claimed and the counter is not advanced (the slot is left for later overwrite). The cost argument is the step size: 0xfd writes the blocked marker directly, otherwise the byte is raised by cost and clamped at 0xfc. The same relaxation is repeated for the six neighbours produced by the walkmesh helper Neighbor(node, index), which returns -1 when the edge does not exist; that call is a thiscall on the walkmesh pointer with two stack args. The byte-at-a-time adds and the repeated reload of the count member are c2 artifacts: entries[count] stores may alias this->count, so the compiler reloads the member for each access instead of keeping it in a register. Reproducing the codegen needs a pointer-typed node argument (compared against -1 as a pointer), unsigned char cost parameters, and the saturation test written as a greater-or-equal else-branch.
 */

#include "je_common.h"

struct FloodNode {
    uint8_t _pad0[0x14];
    int32_t offset;   // +0x14

    int32_t Neighbor(FloodNode* node, int index);
};

struct FloodEntry {
    int32_t id;      // +0
    uint8_t value;   // +4
    uint8_t _pad[3];
};

struct FloodList {
    uint32_t _pad0;      // +0x00
    FloodNode* table;    // +0x04
    FloodEntry* entries; // +0x08
    uint32_t _padC;      // +0x0C
    int count;           // +0x10

    void Insert(FloodNode* node, uint8_t cost, uint8_t extra);
};

void FloodList::Insert(FloodNode* node, uint8_t cost, uint8_t extra) {
    if (node != (FloodNode*)-1) {
        entries[count].id = (int32_t)node;
        entries[count].value = ((uint8_t*)node)[table->offset];
        uint8_t flag = entries[count].value;
        if (flag < 0xfd) {
            count = count + 1;
            if (cost == 0xfd) {
                ((uint8_t*)node)[table->offset] = 0xfd;
            } else if (flag >= 0xfd - cost) {
                ((uint8_t*)node)[table->offset] = 0xfc;
            } else {
                ((uint8_t*)node)[table->offset] = flag + cost;
            }
        }

        for (int i = 0; i < 6; i++) {
            int32_t n = table->Neighbor(node, i);
            if (n == -1) {
                continue;
            }
            entries[count].id = n;
            entries[count].value = ((uint8_t*)n)[table->offset];
            uint8_t flag2 = entries[count].value;
            if (flag2 >= 0xfd) {
                continue;
            }
            count = count + 1;
            if (extra == 0xfd) {
                ((uint8_t*)n)[table->offset] = 0xfd;
            }
            if (flag2 >= 0xfd - extra) {
                ((uint8_t*)n)[table->offset] = 0xfc;
            } else {
                ((uint8_t*)n)[table->offset] = flag2 + extra;
            }
        }
    }
}
