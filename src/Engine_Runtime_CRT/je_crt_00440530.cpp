// Function: je_crt_00440530
// Address:  0x00440530 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:27:39.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440530
/*
 * Notes:
 * CActionQueue::ProcessCurrentSlot (0x00440530) evaluates the active slot in an embedded 11-entry action/style table and dispatches begin/end notifications to the owning creature when a matching style entry is found.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CActionQueue*): m_pOwner (+0x00, CCreature*), followed by an embedded CActionTable sub-object m_Table at +0x14 (confirmed by sibling 0x004405c0 passing `this+0x14` as `ecx` to a member method).
 * - CActionTable: m_aSlots[11] (+0x00, 0x40 bytes per CActionSlot: m_nType at +0x00, m_nSub at +0x08), padding at +0x2c0, and m_nCurrent index at +0x2c4 (object offset +0x2d8).
 * - CCreature: m_id (+0x08, 4-byte CObjectId passed by value with self-assignment-checked copy constructor/operator= and no destructor) and Refresh() (0x4bbf20).
 * - g_pGameApp (0x76c924): m_pStore (+0xac, CStyleStore*) accessed via inline GetStore() with Lookup(nType, nSub) (0x43f4c0).
 * 
 * Algorithm & Side Effects:
 * Checks `m_Table.GetCurrentType() != -1`. If active, queries `g_pGameApp->GetStore()->Lookup(m_Table.GetCurrentType(), m_Table.GetCurrentSub())`. When the returned count/ID is > 0, calls `m_pOwner->Refresh()`, then calls `SendStyleBegin(m_pOwner->m_id, nCount, 1)` (0x502e30); if that returns non-zero, calls `SendStyleEnd(m_pOwner->m_id, nCount, 0)` (0x5039c0).
 * 
 * Compiler Codegen Notes:
 * Modeling `+0x14` as an embedded `CActionTable` with `const` inline `GetCurrentType()` and `GetCurrentSub()` accessors naturally prevents MSVC 7.1 (/O2) from CSE-merging the two `m_nCurrent << 6` index computations in `Lookup(...)` (without any `volatile`!), and `g_pGameApp->GetStore()` aligns register allocation so the second send reuses `esi` for `m_pOwner` (52/52 instructions, stack_delta == 0).
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CObjectId {
    int32_t m_nId;
    CObjectId(const CObjectId& other) { *this = other; }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CCreature {
    char m_pad00[8];
    CObjectId m_id;
    void Refresh();
};

struct CStyleStore {
    int32_t Lookup(int32_t nType, int32_t nSub);
};

struct CGameApp {
    char m_pad00[0xac];
    CStyleStore* m_pStore;
    CStyleStore* GetStore() { return m_pStore; }
};

extern CGameApp* g_pGameApp;

int32_t SendStyleBegin(CObjectId id, int32_t nCount, int32_t bFlag);
int32_t SendStyleEnd(CObjectId id, int32_t nCount, int32_t bFlag);

struct CActionSlot {
    int32_t m_nType;
    int32_t m_nField04;
    int32_t m_nSub;
    char m_pad0C[0x40 - 0x0c];
};

struct CActionTable {
    CActionSlot m_aSlots[11];
    int32_t m_nPad;
    int32_t m_nCurrent;
    int32_t GetCurrentType() const { return m_aSlots[m_nCurrent].m_nType; }
    int32_t GetCurrentSub() const { return m_aSlots[m_nCurrent].m_nSub; }
};

struct CActionQueue {
    CCreature* m_pOwner;
    char m_pad04[0x10];
    CActionTable m_Table;
    void ProcessCurrentSlot();
};

void CActionQueue::ProcessCurrentSlot()
{
    if (m_Table.GetCurrentType() != -1) {
        int32_t nCount = g_pGameApp->GetStore()->Lookup(m_Table.GetCurrentType(), m_Table.GetCurrentSub());
        if (nCount > 0) {
            m_pOwner->Refresh();
            if (SendStyleBegin(m_pOwner->m_id, nCount, 1)) {
                SendStyleEnd(m_pOwner->m_id, nCount, 0);
            }
        }
    }
}
