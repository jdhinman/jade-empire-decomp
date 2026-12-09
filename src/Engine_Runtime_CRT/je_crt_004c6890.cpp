// Function: je_crt_004c6890
// Address:  0x004c6890 (626 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:09:12.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c6890
/*
 * Notes:
 * CCreatureNode::ResetCreatureState performs a full teardown and state reset of a creature instance in the BioWare Aurora/Odyssey engine runtime (626 bytes, __thiscall with `this` in ECX and zero stack parameters).
 * 
 * Key Subsystem & Parameters:
 * - Detaches the creature from its active area (`DetachFromArea`) and unregisters its object identifier (`m_oidSelf` at offset `0x008`) via `UnregisterCreatureObjectId`, passing the 4-byte `CObjectId` wrapper by value (whose copy constructor guards against self-copy `this != &other`).
 * - Releases heap-allocated pathfinding buffers at offsets `0x3e8` and `0x3e4` using CRT `free` and nulls both pointers.
 * - Resets waypoint count (`0x3ec`) to 0 and zeroes the 3-component velocity/target vector at `0x3f0..0x3fb` via temporary `CExoVector3(0.0f, 0.0f, 0.0f)` construction.
 * - Destroys owned subobjects: `m_pCombatTracker` (`0x524`, non-trivial destructor, nulled unconditionally), calls `ClearCombatBindings`, then destroys `m_pVisualState` (`0x620`) and auxiliary buffers (`0x574`, `0x578`) conditionally with nulling.
 * - Resets scalar state fields: movement scale (`0x570` = `1.0f`), faction/visibility mask (`0x4e8` = `0x7f`), 16-bit state flags (`0x4f6` = `0`), and numerous runtime counters/pointers across `0x394..0x7a0`.
 * - Clears embedded `m_modifierList` (`0x678`) with argument `0` and resets `m_stateTracker` (`0x58c`) passing `this`.
 * - Iterates the dynamic `CEffectArray` (`CExoArrayList` layout at `0x464`: `m_nCount`, `m_nAllocated`, `m_pElements`), accessing each element via bounds-checked `operator[]` (reporting `exobase.h` line `0x72b` through `g_pExoBase->m_pAssertHandler` on out-of-range access), deleting non-null entries, and freeing the backing array.
 * - Marks the reset flag (`0x794` = `1`), resets primary and secondary timers with `0`, copies the global invalid target sentinel into `0x77c`, and sets indices `0x66c` and `0x670` to `-1`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) allocates a 12-byte stack frame (`sub esp, 0xc`) exclusively for the `CExoVector3(0,0,0)` temporary, interleaves its stores with the `m_pCombatTracker` null-check, caches zero in EDI across the entire function, and folds the twin `-1` stores into `or eax, 0xffffffff`.
 */

#include "je_common.h"
#include <stdlib.h>

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CExoVector3 {
    float x;
    float y;
    float z;
    CExoVector3() {}
    CExoVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CExoAssertHandler {
    void ReportAssert(int32_t line, const char* file, const char* message);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_nInvalidCreatureTarget;

extern "C" void UnregisterCreatureObjectId(CObjectId oid);

struct CCombatTracker {
    ~CCombatTracker();
};

struct CVisualState {
    ~CVisualState();
};

struct CCreatureEffectEntry {
    ~CCreatureEffectEntry();
};

struct CEffectArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    CCreatureEffectEntry** m_pElements;

    CCreatureEffectEntry*& operator[](int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pExoBase->m_pAssertHandler->ReportAssert(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[index];
    }

    void Clear() {
        if (m_pElements != NULL) {
            delete[] m_pElements;
            m_pElements = NULL;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }
};

struct CModifierList {
    void ClearAll(int32_t bNotify);
};

struct CCreatureNode;

struct CCreatureStateTracker {
    void ResetForCreature(CCreatureNode* pCreature);
};

struct CCreatureNode {
    uint8_t m_pad000[0x8];
    CObjectId m_oidSelf;                     // 0x008
    uint8_t m_pad00c[0x388];
    uint32_t m_nField394;                    // 0x394
    uint8_t m_pad398[0x4c];
    void* m_pPathBufferA;                    // 0x3e4
    void* m_pPathBufferB;                    // 0x3e8
    uint32_t m_nPathWaypointCount;           // 0x3ec
    CExoVector3 m_vMoveVelocity;             // 0x3f0
    uint8_t m_pad3fc[0x68];
    CEffectArray m_aEffectEntries;           // 0x464
    uint32_t m_nField470;                    // 0x470
    uint8_t m_pad474[0x60];
    uint32_t m_nField4d4;                    // 0x4d4
    uint32_t m_nField4d8;                    // 0x4d8
    uint8_t m_pad4dc[0xc];
    uint32_t m_nFactionFlags;                // 0x4e8
    uint8_t m_pad4ec[0xa];
    uint16_t m_wStateBits;                   // 0x4f6
    uint8_t m_pad4f8[0x2c];
    CCombatTracker* m_pCombatTracker;        // 0x524
    uint8_t m_pad528[0x1c];
    uint32_t m_nField544;                    // 0x544
    uint32_t m_nField548;                    // 0x548
    uint8_t m_pad54c[0x24];
    float m_fMovementScale;                  // 0x570
    int32_t* m_pAuxBufferA;                  // 0x574
    int32_t* m_pAuxBufferB;                  // 0x578
    uint8_t m_pad57c[0xc];
    uint32_t m_nField588;                    // 0x588
    CCreatureStateTracker m_stateTracker;    // 0x58c
    uint8_t m_pad58d[0x2b];
    uint32_t m_nField5b8;                    // 0x5b8
    uint32_t m_nField5bc;                    // 0x5bc
    uint32_t m_nField5c0;                    // 0x5c0
    uint32_t m_nField5c4;                    // 0x5c4
    uint8_t m_pad5c8[0x4c];
    uint32_t m_nField614;                    // 0x614
    uint8_t m_pad618[0x8];
    CVisualState* m_pVisualState;            // 0x620
    uint32_t m_nField624;                    // 0x624
    uint8_t m_pad628[0x4];
    uint32_t m_nField62c;                    // 0x62c
    uint8_t m_pad630[0x24];
    uint32_t m_nField654;                    // 0x654
    uint8_t m_pad658[0x4];
    uint32_t m_nField65c;                    // 0x65c
    uint32_t m_nField660;                    // 0x660
    uint8_t m_pad664[0x4];
    uint32_t m_nField668;                    // 0x668
    int32_t m_nField66c;                     // 0x66c
    int32_t m_nField670;                     // 0x670
    uint8_t m_pad674[0x4];
    CModifierList m_modifierList;            // 0x678
    uint8_t m_pad679[0x103];
    uint32_t m_nTargetObjectId;              // 0x77c
    uint8_t m_pad780[0x14];
    uint32_t m_nIsReset;                     // 0x794
    uint32_t m_nField798;                    // 0x798
    uint32_t m_nField79c;                    // 0x79c
    uint32_t m_nField7a0;                    // 0x7a0

    void DetachFromArea();
    void ClearCombatBindings();
    void ResetPrimaryTimers(int32_t bPreserve);
    void ResetSecondaryTimers(int32_t bPreserve);

    void ResetCreatureState();
};

void CCreatureNode::ResetCreatureState() {
    DetachFromArea();
    UnregisterCreatureObjectId(m_oidSelf);

    if (m_pPathBufferB != NULL) {
        free(m_pPathBufferB);
        m_pPathBufferB = NULL;
    }
    if (m_pPathBufferA != NULL) {
        free(m_pPathBufferA);
        m_pPathBufferA = NULL;
    }

    m_nPathWaypointCount = 0;
    m_vMoveVelocity = CExoVector3(0.0f, 0.0f, 0.0f);

    if (m_pCombatTracker != NULL) {
        delete m_pCombatTracker;
    }
    m_pCombatTracker = NULL;

    ClearCombatBindings();

    m_fMovementScale = 1.0f;
    m_nField614 = 0;
    m_nField470 = 0;
    m_nFactionFlags = 0x7f;
    m_nField62c = 0;

    if (m_pVisualState != NULL) {
        delete m_pVisualState;
        m_pVisualState = NULL;
    }
    if (m_pAuxBufferA != NULL) {
        delete m_pAuxBufferA;
        m_pAuxBufferA = NULL;
    }
    if (m_pAuxBufferB != NULL) {
        delete m_pAuxBufferB;
        m_pAuxBufferB = NULL;
    }

    m_modifierList.ClearAll(0);

    m_nField624 = 0;
    m_nField5b8 = 0;
    m_nField5bc = 0;
    m_nField5c0 = 0;
    m_nField5c4 = 0;
    m_wStateBits = 0;
    m_nField588 = 0;
    m_nField394 = 0;
    m_nField654 = 0;
    m_nField65c = 0;
    m_nField660 = 0;

    m_stateTracker.ResetForCreature(this);

    for (int32_t i = 0; i < m_aEffectEntries.m_nCount; i++) {
        CCreatureEffectEntry* pEntry = m_aEffectEntries[i];
        if (pEntry != NULL) {
            delete pEntry;
        }
    }
    m_aEffectEntries.Clear();

    m_nIsReset = 1;
    m_nField4d8 = 0;
    ResetPrimaryTimers(0);
    ResetSecondaryTimers(0);

    m_nField544 = 0;
    m_nField548 = 0;
    m_nField668 = 0;
    m_nField798 = 0;
    m_nField79c = 0;
    m_nField7a0 = 0;
    m_nField4d4 = 0;
    m_nTargetObjectId = g_nInvalidCreatureTarget;
    m_nField66c = -1;
    m_nField670 = -1;
}
