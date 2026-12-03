// Function: je_render_00615d30
// Address:  0x00615d30 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:15.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615d30
/*
 * Notes:
 * Function sub_00615d30 in Aurora_Renderer_D3D9.cpp is a __thiscall visibility/cull-region test (1 stack argument, ret 0x4, returning bool in al) that determines whether a render object's underlying scene node falls inside any active 2D XY culling/bounding region on the renderer culler instance. Struct layout: RenderObject+0x38 holds SceneNode* node; SceneNode+0x44 holds NodeInfo* info and SceneNode+0x78 holds a Vector3 position (x at +0x78, y at +0x7c); NodeInfo+0x51 holds a byte flags field whose bit 0 (0x1) selects an alternate detailed test; AuroraCuller+0x10 holds CullRegion** regions and +0x14 holds signed int32_t regionCount; each CullRegion holds a Vector3 minBounds at +0x4c (x=+0x4c, y=+0x50) and Vector3 maxBounds at +0x58 (x=+0x58, y=+0x5c). Behavior and edge cases: if obj->node is null, it returns false immediately without saving callee-saved registers. If node->info is non-null and bit 0 of info->flags is set, it overwrites the stack argument with node and tail-calls CheckNodeDetailed(node) via jmp. Otherwise, if regionCount <= 0 it returns false; for each region it checks position.x >= minBounds.x && position.y >= minBounds.y && position.x <= maxBounds.x && position.y <= maxBounds.y using x87 fld/fcomp/fnstsw (returning true on the first inclusive 2D AABB hit, and treating NaN coordinates as outside due to unordered FPU flags). Codegen note: MSVC .NET 2003 (/O2 /Ob2) folds direct if (info && (info->flags & 1)) into test BYTE PTR [eax+0x51], 0x1, whereas evaluating the null-checked flag via a ternary bool expression (matching a null-safe inline getter) emits the exact mov al, BYTE PTR [eax+0x51]; and al, 0x1; je sequence and preserves late shrink-wrapped pushes of ebx, esi, and edi.
 */

#include "je_common.h"

struct NodeInfo {
    uint8_t pad_00[0x51];
    uint8_t flags;
};

struct SceneNode {
    uint8_t pad_00[0x44];
    NodeInfo* info;
    uint8_t pad_48[0x30];
    Vector3 position;
};

struct RenderObject {
    uint8_t pad_00[0x38];
    SceneNode* node;
};

struct CullRegion {
    uint8_t pad_00[0x4c];
    Vector3 minBounds;
    Vector3 maxBounds;
};

class AuroraCuller {
public:
    uint8_t pad_00[0x10];
    CullRegion** regions;
    int32_t regionCount;

    bool CheckNodeDetailed(SceneNode* node);
    bool sub_00615d30(RenderObject* obj);
};

bool AuroraCuller::sub_00615d30(RenderObject* obj) {
    SceneNode* node = obj->node;
    if (!node) {
        return false;
    }
    bool detailed = node->info ? ((node->info->flags & 1) != 0) : false;
    if (detailed) {
        return CheckNodeDetailed(node);
    }
    for (int32_t i = 0; i < regionCount; ++i) {
        CullRegion* region = regions[i];
        if (node->position.x >= region->minBounds.x &&
            node->position.y >= region->minBounds.y &&
            node->position.x <= region->maxBounds.x &&
            node->position.y <= region->maxBounds.y) {
            return true;
        }
    }
    return false;
}
