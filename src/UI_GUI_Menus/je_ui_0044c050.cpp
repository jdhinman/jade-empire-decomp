// Function: je_ui_0044c050
// Address:  0x0044c050 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:18:49.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044c050
/*
 * Notes:
 * UI_GUI_Menus.cpp helper that canonicalises a UI record id against the shared resolver service (je_ai_0044b8c0) driven by the row index a UI row source reports through its 72nd vtable slot. Inputs: the current record id (kept in a caller-saved local that doubles as the return register) and a row-source interface; state read from the GuiMenu object at +0x4c (slot array), +0x50 (slot count) and +0x54 (offset table), plus the global hub at +0xac/+0x0c. Behaviour: resolve id for row; while the resolver still knows the id, bump it by the slot table's base offset whenever the slot record for that row is flagged at +0x1c, then resolve the bumped id again. Stops on -1 (unknown id) and returns the last good id, so a chain of aliased/offset entries collapses to one canonical id in a single call. Invariants for modders: the row index never changes inside the loop (only the id walks), the hub is re-read every iteration because the resolver call clobbers caller-saved registers, the +0x1c flag is the only thing that gates the offset, and -1 is the sentinel, not an error code. Edge cases: an out-of-range row makes the ternary yield NULL and the +0x1c test dereferences it - the shipped binary has the same latent crash, so a mod that feeds rows >= m_nSlotCount must widen the array or clamp the index. The 0xBC slot stride means adding a field to the record struct requires rebuilding every -offset in the slot table, and the +0x4 base offset is stored per-object, so reusing this helper across menus inherits each menu's own offset table.
 */

#include "je_common.h"

// ---------------------------------------------------------------------------
// UI_GUI_Menus.cpp — record-id resolution through the shared service chain.
//
// A UI list asks its row source for a row index, hands the current record id
// to the resolver service, and keeps walking the chain: every hop that lands
// on a flagged slot record gets the slot table's base offset added before the
// next resolve. The walk stops as soon as the resolver reports "no such id"
// (-1) and the last successfully resolved id is handed back to the caller.
// ---------------------------------------------------------------------------

class IdResolver {
public:
    int Resolve(void* value, int index);
};

struct ResolverNode {
    char m_pad00[0x0c];
    IdResolver* m_pResolver;
};

struct ResolverHub {
    char m_pad00[0xac];
    ResolverNode* m_pNode;
};

extern ResolverHub* g_pResolverHub;

struct MenuSlot {
    class MenuRecord* m_pRecord;
    char m_pad04[0xb8];
};

struct MenuRecord {
    char m_pad00[0x1c];
    int32_t m_bNeedsBaseOffset;
};

struct OffsetTable {
    char m_pad00[0x04];
    int32_t m_nBaseOffset;
};

struct IRowSource {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_0a();
    virtual void vfn_0b();
    virtual void vfn_0c();
    virtual void vfn_0d();
    virtual void vfn_0e();
    virtual void vfn_0f();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_1a();
    virtual void vfn_1b();
    virtual void vfn_1c();
    virtual void vfn_1d();
    virtual void vfn_1e();
    virtual void vfn_1f();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_2a();
    virtual void vfn_2b();
    virtual void vfn_2c();
    virtual void vfn_2d();
    virtual void vfn_2e();
    virtual void vfn_2f();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_3a();
    virtual void vfn_3b();
    virtual void vfn_3c();
    virtual void vfn_3d();
    virtual void vfn_3e();
    virtual void vfn_3f();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual int32_t GetRowIndex();
};

class GuiMenu {
public:
    char m_pad00[0x4c];
    MenuSlot* m_pSlots;
    uint32_t m_nSlotCount;
    OffsetTable* m_pOffsetTable;

    int ResolveRecordId(void* value, IRowSource* rowSource);
};

int GuiMenu::ResolveRecordId(void* value, IRowSource* rowSource) {
    void* resolved = value;
    int32_t row = rowSource->GetRowIndex();
    ResolverNode* node = g_pResolverHub->m_pNode;
    int32_t id = node->m_pResolver->Resolve(resolved, row);
    if (id != -1) {
        do {
            MenuRecord* record =
                (row < m_nSlotCount) ? m_pSlots[row].m_pRecord : (MenuRecord*)0;
            if (record->m_bNeedsBaseOffset != 0) {
                id += m_pOffsetTable->m_nBaseOffset;
            }
            resolved = (void*)id;
            node = g_pResolverHub->m_pNode;
            id = node->m_pResolver->Resolve(resolved, row);
        } while (id != -1);
    }
    return (int)resolved;
}
