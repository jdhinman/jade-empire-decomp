// Function: je_ai_004da410
// Address:  0x004da410 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:31:14.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da410
/*
 * Notes:
 * This is the teardown path of the AI walk-mesh slot table and it documents the ownership split the engine uses for walk-mesh resources, which is useful for anyone reimplementing or extending the pathing subsystem. The table is fixed at twelve slots: twelve kind dwords from +0x04 to +0x33, twelve pointers from +0x34 to +0x63, a spare word at +0x64 and the live-count word at +0x66. Kind 4 is an exclusively owned object: the engine first runs its Shutdown thiscall, which in this build resolves to a 14-byte helper at je_render_005a1a50 that frees the object's own internal buffer, and then releases the object block through the CRT free, so the object is fully gone and the slot is nulled. Kind 5 is a shared object: it is handed to the registrar owner through a one-argument thiscall (je_res_00697a40, ret 0x4, which runs the object's cleanup and then frees the block) and only while the registrar is alive; when the registrar owner is null the object and the slot are both left untouched, so a kind-5 slot can survive a Clear while the registrar is down. Kinds other than 4 and 5 keep their pointer and are skipped silently. The count word is deliberately re-read every iteration, so the two calls are allowed to grow or shrink the table mid-walk; a reimplementation that caches the count in a local would change behaviour whenever Shutdown or Release touches the same table. The cursor reaches the kind array through a negative displacement, a direct consequence of the arrays being adjacent members of one object, and the count compare is a 16-bit compare at the loop entry because the count member is an unsigned short.
 */

#include "je_common.h"

void __cdecl je_free(void* p);

struct CSlot {
    int m_pad00;
    void Shutdown();
};

struct CRegistrar {
    char m_pad00[0x9c];
    CRegistrar* m_pOwner;
    void Release(CSlot* p);
};

extern CRegistrar* g_pRegistrar;

class CWalkMeshTable {
public:
    char m_pad00[4];
    int m_kinds[12];
    CSlot* m_slots[12];
    unsigned short m_pad64;
    unsigned short m_count;

    void Clear();
};

void CWalkMeshTable::Clear()
{
    for (int i = 0; i < m_count; ++i) {
        CSlot* p = m_slots[i];
        if (p == 0)
            continue;
        int kind = m_kinds[i];
        if (kind == 4) {
            p->Shutdown();
            je_free(p);
            m_slots[i] = 0;
        } else if (kind == 5) {
            if (g_pRegistrar->m_pOwner != 0) {
                g_pRegistrar->m_pOwner->Release(p);
                m_slots[i] = 0;
            }
        }
    }
}
