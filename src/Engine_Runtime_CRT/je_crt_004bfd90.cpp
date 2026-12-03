// Function: je_crt_004bfd90
// Address:  0x004bfd90 (282 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:47:34.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bfd90
/*
 * Notes:
 * ### Overview
 * `sub_004bfd90` (`CEntity::InitModel`) tears down an entity's existing visual/attachment helper state and rebuilds its primary `0x98`-byte model/controller object (`m_p520`) and `0x78`-byte companion controller (`m_p524`).
 * 
 * ### Execution Flow
 * 1. Calls `this->Cleanup()` (`sub_004b8790`).
 * 2. If `m_p524` (`0x78` bytes) is non-null, destroys its embedded `0x0C`-byte dynamic array at offset `0x68` (`sub_005a1a50`) and frees `m_p524` via `operator delete`, then zeroes `m_p524`.
 * 3. Allocates a new `0x98`-byte `CSub98` (`sub_00500f50`) into `m_p520` under EH `trylevel 0`, then copies this entity's object ID (`this->m_oId` at offset `+0x08`) into `m_p520->m_n54`.
 * 4. Checks `rResRef.IsValid()` (`sub_00654ed0`). If valid, invokes virtual `m_p520->Load(rResRef, nArg2)` (vtable offset `+0x18`, passing the 16-byte `CResRef` by value) and calls `this->Update(0)` (`sub_004be3d0`).
 * 5. Allocates a new `0x78`-byte `CSub78(m_p520)` (`sub_00450250`) under EH `trylevel 1` and stores it in `m_p524`.
 * 
 * ### Modding Notes
 * - Passing an empty/invalid `CResRef` still recreates `m_p520` and `m_p524` with the entity's object ID linked at `m_p520+0x54`, while skipping the virtual model load and `Update(0)` call.
 */

#include "je_common.h"

struct CArray0C {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CArray0C();
};

struct CResRefEx : public CResRef {
    int32_t IsValid() const;
};

struct CObjectId {
    uint32_t m_id;
    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
        return *this;
    }
};

class CSub98 {
public:
    uint8_t m_pad04[0x50];
    uint32_t m_n54;
    uint8_t m_pad58[0x40];

    CSub98();
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void Load(CResRef resRef, int32_t nArg2);
};

class CSub78 {
public:
    uint8_t m_pad00[0x68];
    CArray0C m_arr68;
    uint8_t m_pad74[0x04];

    CSub78(CSub98* pOwner);
};

class CEntity {
public:
    uint8_t m_pad00[0x08];
    CObjectId m_oId;
    uint8_t m_pad0C[0x514];
    CSub98* m_p520;
    CSub78* m_p524;

    void Cleanup();
    void Update(int32_t nVal);
    void InitModel(const CResRefEx& rResRef, int32_t nArg2);
};

void CEntity::InitModel(const CResRefEx& rResRef, int32_t nArg2) {
    Cleanup();
    if (m_p524) {
        delete m_p524;
    }
    m_p524 = 0;
    m_p520 = new CSub98();
    CObjectId tmp;
    tmp = m_oId;
    m_p520->m_n54 = tmp.m_id;
    if (rResRef.IsValid()) {
        m_p520->Load(rResRef, nArg2);
        Update(0);
    }
    m_p524 = new CSub78(m_p520);
}
