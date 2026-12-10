// Function: je_game_00461830
// Address:  0x00461830 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:09:39.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461830
/*
 * Notes:
 * Subsystem & Role:
 * `CObjectFactory::CreateObjectFromResRef` (0x00461830, 248 bytes) is a `__thiscall` (unused `this`, `ret 0x14`) object-spawning helper in `BioWare_GameLogic.cpp` (called from 0x004922e0, 0x004e72b0, 0x004e74a0, and 0x004eef00). It extracts the current area index from `CClientState::m_nCurrentAreaId`, allocates a new `CGameObject` of the requested type, and loads its blueprint template from `cResRef`.
 * 
 * Parameters & Key Struct Offsets:
 * - `cResRef` (`CResRef`, 16 bytes by value on stack at `[esp+0x2c..0x38]`): Template resource reference (`operator=` at 0x00655020 returning `CResRef` via sret, `operator!=(const char*)` at 0x00654f00).
 * - `nObjectType` (`int32_t`, `[esp+0x3c]` -> `EDI`): Aurora game-object type code (`0xe` receives an empty-ResRef guard before loading).
 * - `g_pClientExoApp` (0x0076c924): `+0xa0` `m_pClientState` (`+0x11c` `m_nCurrentAreaId`, `AllocateObject(uint32_t, int32_t)` at 0x00461670).
 * - Global object-ID bit-extraction tables: `g_nAreaGlobalFlagMask` (0x006e8350 = `0x20000`), `g_nAreaGlobalIndexMask` (0x006e8368 = `0x1ffff`), `g_nAreaGlobalIndexShift` (0x006e836c = `0`), `g_nAreaLocalIndexMask` (0x006e8360 = `0x3fff`), `g_nAreaLocalIndexShift` (0x006e8364 = `0`).
 * - `CGameObject`: `+0x0c` `m_cTemplateResRef` (16B `CResRef`), vtable `+0x8c` (slot 35) `LoadFromTemplate()`.
 * 
 * Algorithm & Side Effects:
 * 1. Extracts `nAreaIndex` from `m_nCurrentAreaId` using either the global mask/shift (when `g_nAreaGlobalFlagMask` bit is set) or the local mask/shift.
 * 2. Allocates a `CGameObject` via `pState->AllocateObject(nAreaIndex, nObjectType)`. Returns NULL if allocation fails.
 * 3. For `nObjectType != 0xe`, unconditionally calls `pObject->ApplyTemplate(cResRef)` (copies `cResRef` into `m_cTemplateResRef` and invokes virtual `LoadFromTemplate()`) and returns `pObject`.
 * 4. For `nObjectType == 0xe`, checks `cResRef != ""` (empty string at 0x006e1635) first and only invokes `ApplyTemplate(cResRef)` when non-empty. Returns `pObject`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Inlining `ApplyTemplate(CResRef cResRef)` (passing `CResRef` by value) reproduces the 32-byte stack frame (`sub esp, 0x20`): 16 bytes for the by-value parameter copy and 16 bytes for `CResRef::operator=`'s sret temporary.
 * - Mutating `nAreaIndex` in-place (`&= mask`) and hoisting `nAreaIndex >>= nShift;` after the `if`/`else` makes MSVC 7.1 `/O2` emit `and eax, DWORD PTR ds:<addr>; mov ecx, DWORD PTR ds:<addr>` directly (`77/77` instructions, `stack_delta = 0`).
 */

struct CResRef {
    char m_resRef[16];

    CResRef operator=(const CResRef& rhs);
    int32_t operator!=(const char* szStr);
};

class CGameObject {
public:
    uint8_t m_pad04[0x8];
    CResRef m_cTemplateResRef;

    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void LoadFromTemplate();

    void ApplyTemplate(CResRef cResRef) {
        m_cTemplateResRef = cResRef;
        LoadFromTemplate();
    }
};

class CClientState {
public:
    uint8_t  m_pad00[0x11c];
    uint32_t m_nCurrentAreaId;

    CGameObject* AllocateObject(uint32_t nAreaIndex, int32_t nObjectType);
};

class CClientExoApp {
public:
    uint8_t       m_pad00[0xa0];
    CClientState* m_pClientState;
};

extern CClientExoApp* g_pClientExoApp;
extern uint32_t g_nAreaGlobalFlagMask;
extern uint32_t g_nAreaGlobalIndexMask;
extern uint32_t g_nAreaGlobalIndexShift;
extern uint32_t g_nAreaLocalIndexMask;
extern uint32_t g_nAreaLocalIndexShift;

class CObjectFactory {
public:
    CGameObject* CreateObjectFromResRef(CResRef cResRef, int32_t nObjectType);
};

CGameObject* CObjectFactory::CreateObjectFromResRef(CResRef cResRef, int32_t nObjectType) {
    CClientState* pState = g_pClientExoApp->m_pClientState;
    uint32_t nAreaIndex = pState->m_nCurrentAreaId;
    uint32_t nShift;
    if (nAreaIndex & g_nAreaGlobalFlagMask) {
        nAreaIndex &= g_nAreaGlobalIndexMask;
        nShift = g_nAreaGlobalIndexShift;
    } else {
        nAreaIndex &= g_nAreaLocalIndexMask;
        nShift = g_nAreaLocalIndexShift;
    }
    nAreaIndex >>= nShift;

    CGameObject* pObject = pState->AllocateObject(nAreaIndex, nObjectType);
    if (pObject == 0) {
        return 0;
    }

    if (nObjectType != 0xe) {
        pObject->ApplyTemplate(cResRef);
        return pObject;
    }

    if (cResRef != "") {
        pObject->ApplyTemplate(cResRef);
    }
    return pObject;
}
