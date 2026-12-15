// Function: je_anim_004ab050
// Address:  0x004ab050 (425 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:27:19.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ab050
/*
 * Notes:
 * CGamePlaceable::~CGamePlaceable is the virtual destructor of a derived Aurora `CGameObject` entity (such as an animated placeable/prop), releasing owned heap allocations and tearing down twelve embedded subobjects before invoking `~CGameObject`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CGamePlaceable` deriving from `CGameObject` (vtable installed at `+0x000`, base destructor at `0x4D8DA0`).
 * - Heap-owned pointers cleaned up in the destructor body: `m_pPathData` (`+0x290`), `m_pTileArray` (`+0x294`, `CTileEntry[]` of stride `0x10` with non-trivial dtor), `m_pTriggerObj` (`+0x3C0`, polymorphic with virtual deleting destructor), and `m_pEffectList` (`+0x4FC`, `CEffectList*` whose inlined destructor frees its `m_pElements` buffer at `+0x08`).
 * - Embedded members with destructors (destroyed in reverse order, EH states `0xB` down to `0x0`): `+0x53C` (`m_resHelper2`), `+0x4E8` (`m_sTag2`), `+0x48C` (`m_resHelper1`), `+0x480` (`m_sTag1`), `+0x458` (`m_list2`), `+0x440` (`m_sName`), `+0x2A0` (`m_subA`), `+0x234` (`m_animTracker`), `+0x220` (`m_list1`), `+0x1D8` (`m_skeleton`), `+0x1C8` (`m_subB`), and `+0x068` (`m_subC`).
 * 
 * Algorithm & Compiler Codegen:
 * Installs the class vtable, forces `m_resHelper1.Release(1)`, deletes the four owned allocations (zeroing `m_pTriggerObj` conditionally and `m_pEffectList` unconditionally), runs member destructors in reverse declaration order (inlining `~CAnimTracker()` at `+0x234` which restores its vtable and calls `Reset(0xFF)`), and finishes with `~CGameObject()`. MSVC 7.1 tracks all 12 subobjects through SEH states `0xC -> 0xB -> ... -> 0x0 -> -1`.
 */

#include "je_common.h"

class CPathData {
public:
    ~CPathData();
};

class CTileEntry {
public:
    uint32_t m_data[4];
    ~CTileEntry();
};

class CTriggerObject {
public:
    virtual ~CTriggerObject();
};

class CEffectList {
public:
    int m_nNumElements;
    int m_nArraySize;
    void** m_pElements;

    ~CEffectList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }
};

class CExoObjString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nId;
    ~CExoObjString();
};

class CResHelper {
public:
    uint32_t m_pad[4];
    void Release(int bForce);
    ~CResHelper();
};

class CExoListA {
public:
    uint32_t m_pad[4];
    ~CExoListA();
};

class CSubSystemA {
public:
    uint32_t m_pad[4];
    ~CSubSystemA();
};

class CSubSystemB {
public:
    uint32_t m_pad[4];
    ~CSubSystemB();
};

class CSubSystemC {
public:
    uint32_t m_pad[4];
    ~CSubSystemC();
};

class CSkeletonData {
public:
    uint32_t m_pad[4];
    ~CSkeletonData();
};

class CAnimTracker {
public:
    virtual ~CAnimTracker() {
        Reset(0xff);
    }
    void Reset(int nMode);
};

class CGameObject {
public:
    uint8_t m_pad004[0x64];
    virtual ~CGameObject();
};

class CGamePlaceable : public CGameObject {
public:
    CSubSystemC m_subC;              // +0x068 (size 0x10)
    uint8_t m_pad078[0x150];
    CSubSystemB m_subB;              // +0x1c8 (size 0x10)
    CSkeletonData m_skeleton;        // +0x1d8 (size 0x10)
    uint8_t m_pad1e8[0x38];
    CExoListA m_list1;               // +0x220 (size 0x10)
    uint8_t m_pad230[0x4];
    CAnimTracker m_animTracker;      // +0x234 (size 0x4)
    uint8_t m_pad238[0x58];
    CPathData* m_pPathData;          // +0x290
    CTileEntry* m_pTileArray;        // +0x294
    uint8_t m_pad298[0x8];
    CSubSystemA m_subA;              // +0x2a0 (size 0x10)
    uint8_t m_pad2b0[0x110];
    CTriggerObject* m_pTriggerObj;   // +0x3c0
    uint8_t m_pad3c4[0x7c];
    CExoObjString m_sName;           // +0x440 (size 0xc)
    uint8_t m_pad44c[0xc];
    CExoListA m_list2;               // +0x458 (size 0x10)
    uint8_t m_pad468[0x18];
    CExoObjString m_sTag1;           // +0x480 (size 0xc)
    CResHelper m_resHelper1;         // +0x48c (size 0x10)
    uint8_t m_pad49c[0x4c];
    CExoObjString m_sTag2;           // +0x4e8 (size 0xc)
    uint8_t m_pad4f4[0x8];
    CEffectList* m_pEffectList;      // +0x4fc
    uint8_t m_pad500[0x3c];
    CResHelper m_resHelper2;         // +0x53c

    virtual ~CGamePlaceable();
};

CGamePlaceable::~CGamePlaceable() {
    m_resHelper1.Release(1);
    delete m_pPathData;
    delete[] m_pTileArray;
    if (m_pTriggerObj != 0) {
        delete m_pTriggerObj;
        m_pTriggerObj = 0;
    }
    delete m_pEffectList;
    m_pEffectList = 0;
}
