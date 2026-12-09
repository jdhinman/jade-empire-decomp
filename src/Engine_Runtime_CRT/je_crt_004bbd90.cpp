// Function: je_crt_004bbd90
// Address:  0x004bbd90 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:25:54.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbd90
/*
 * Notes:
 * Subsystem: Creature Effect / Tracked Slot Update Callback (Jade Empire gameplay/combat runtime).
 * 
 * Role: `OnCreatureSlotEvent(int nEvent, int nSubEvent, CCreature* pCreature)` (`__cdecl`, 3 stack parameters; only `pCreature` at `[esp+0xc]` is used) flags all tracked slots belonging to a creature as dirty/pending unless the creature currently has effect `0x37` active.
 * 
 * Parameters & Key Struct Offsets:
 * - `pCreature` (`[esp+0xc]`): Pointer to target `CCreature` (early-returns if null).
 *   - `+0x8`: `CObjectID m_oid` (4-byte object identifier wrapper with self-assignment guard in `operator=`).
 *   - `+0x678`: `CCreatureEffects m_Effects` (`HasEffect(0x37)` at `0x58b910`).
 * - `g_pApp` (`0x76c924`): Global application instance.
 *   - `+0xa0`: `CGameManager* m_pGame` (`GetActivePlayer()` at `0x424700`).
 *   - `+0xac`: `CSlotTracker* m_pSlotTracker`, holding `CTrackedSlot* m_pSlots` at `+0x10`.
 * - `CTrackedSlot` (stride `0x20` bytes):
 *   - `+0x00`: `CObjectID m_oid`
 *   - `+0x18`: `int m_bDirty` (set to `1`)
 *   - `+0x1c`: `int m_bPending` (set to `1`)
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `pCreature == NULL`.
 * 2. Copies `pCreature->m_oid` into a local `CObjectID` via `CObjectID::operator=`.
 * 3. Queries `pCreature->m_Effects.HasEffect(0x37)`; if non-zero, exits without modifying slots.
 * 4. Compares the creature's object ID against `g_pApp->m_pGame->GetActivePlayer()->m_oid`:
 *    - If equal (player): scans the first `15` (`0xf`) entries starting at `m_pSlots[0]`.
 *    - Otherwise (non-player): scans `40` (`0x28`) entries starting at `m_pSlots[15]` (`+0x1e0` bytes).
 * 5. For every slot in the chosen range whose `m_oid` matches, sets both `m_bDirty = 1` and `m_bPending = 1`.
 * 
 * Compiler Codegen Notes:
 * Because `pCreature` is kept live in `ecx` and never reloaded from `[esp+0xc]`, MSVC 7.1 `/O2` overlays the local `CObjectID` onto the dead parameter slot `[esp+0xc]` (0-byte stack frame) and emits the inlined self-assignment check `lea eax, [ecx+0x8]; lea edx, [esp+0xc]; cmp edx, eax`, reading `[esp+0x10]` after `push esi` on the self-assignment branch.
 */

struct CObjectID {
    unsigned int m_nID;

    CObjectID& operator=(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
        return *this;
    }
};

struct CCreatureEffects {
    int HasEffect(int nEffectID);
};

struct CCreature {
    unsigned char m_pad00[0x8];
    CObjectID m_oid;
    unsigned char m_pad0c[0x66c];
    CCreatureEffects m_Effects;
};

struct CGameManager {
    CCreature* GetActivePlayer();
};

struct CTrackedSlot {
    CObjectID m_oid;
    unsigned char m_pad04[0x14];
    int m_bDirty;
    int m_bPending;
};

struct CSlotTracker {
    unsigned char m_pad00[0x10];
    CTrackedSlot* m_pSlots;
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;
    unsigned char m_padA4[0x8];
    CSlotTracker* m_pSlotTracker;
};

extern CClientApp* g_pApp;

void OnCreatureSlotEvent(int nEvent, int nSubEvent, CCreature* pCreature) {
    if (!pCreature) {
        return;
    }

    CObjectID oid;
    oid = pCreature->m_oid;

    if (pCreature->m_Effects.HasEffect(0x37)) {
        return;
    }

    CTrackedSlot* pSlots;
    int nCount;
    if (oid.m_nID == g_pApp->m_pGame->GetActivePlayer()->m_oid.m_nID) {
        pSlots = g_pApp->m_pSlotTracker->m_pSlots;
        nCount = 0xf;
    } else {
        pSlots = g_pApp->m_pSlotTracker->m_pSlots + 0xf;
        nCount = 0x28;
    }

    for (int i = 0; i < nCount; ++i) {
        if (pSlots[i].m_oid.m_nID == oid.m_nID) {
            pSlots[i].m_bDirty = 1;
            pSlots[i].m_bPending = 1;
        }
    }
}
