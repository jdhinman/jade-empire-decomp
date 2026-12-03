// Function: je_res_006501b0
// Address:  0x006501b0 (277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:12:56.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006501b0
/*
 * Notes:
 * ### Overview
 * `sub_006501b0` (`CResGFF::CResGFF`) is the overloaded resource-loading constructor for BioWare's GFF (`Generic File Format`) reader (`CResGFF`, derived from `CRes`). Given a resource type ID, 4-character GFF header tag (`sType`, e.g., `"UTC "`, `"ARE "`, `"IFO "`), and `CResRef`, it initializes the GFF header/table bookkeeping fields and immediately demands the resource through `g_pExoResMan`.
 * 
 * ### Initialization & Loading Flow
 * - Constructs base `CRes` (`sub_006554a0`, EH `trylevel 0`).
 * - Sets default capacity/allocation increments at `+0x28..+0x3C`: `0x6E`, `0x286`, `0x62`, `0x72C`, `0xFD4`, `0xFD4`.
 * - Zeroes 15 pointer/count dwords at `+0x40..+0x78`, plus flags at `+0x8C` and `+0x94..+0x9C`.
 * - Zeroes and copies the 4-byte GFF type tag into `m_szType` at `+0x8D` via `strncpy`.
 * - Registers `this` with `g_pExoResMan->SetResObject(pResRef, nResType, this)` (`sub_00655a10`) and calls `Demand()` (`sub_006578d0`).
 * - If `m_n10` (`CRes` data pointer/loaded flag) is zero, releases the resource via `g_pExoResMan->Release(this)` (`sub_00657dd0`); otherwise marks `m_n9C = 1` (loaded).
 * 
 * ### Modding Notes
 * - `m_n9C` (`+0x9C`) is the primary validity flag checked by callers (`sub_0042ba90`, `sub_0045bb20`, `sub_004625c0`, etc.) to determine whether the GFF resource loaded successfully.
 */

#include "je_common.h"
#include <string.h>

class CRes {
public:
    uint8_t m_pad04[0x0c];
    int32_t m_n10;
    uint8_t m_pad14[0x14];

    CRes();
    virtual ~CRes();
};

class CResGFF;

struct CExoResMan {
    void SetResObject(const CResRef* pResRef, uint32_t nResType, CResGFF* pRes);
    void Release(CResGFF* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResGFF : public CRes {
public:
    int32_t m_n28;
    int32_t m_n2C;
    int32_t m_n30;
    int32_t m_n34;
    int32_t m_n38;
    int32_t m_n3C;
    int32_t m_n40;
    int32_t m_n44;
    int32_t m_n48;
    int32_t m_n4C;
    int32_t m_n50;
    int32_t m_n54;
    int32_t m_n58;
    int32_t m_n5C;
    int32_t m_n60;
    int32_t m_n64;
    int32_t m_n68;
    int32_t m_n6C;
    int32_t m_n70;
    int32_t m_n74;
    int32_t m_n78;
    uint8_t m_pad7C[0x10];
    uint8_t m_b8C;
    char m_szType[4];
    uint8_t m_pad91[3];
    int32_t m_n94;
    int32_t m_n98;
    int32_t m_n9C;

    CResGFF(uint32_t nResType, const char* sType, const CResRef* pResRef);
    void Demand();
};

CResGFF::CResGFF(uint32_t nResType, const char* sType, const CResRef* pResRef) {
    m_n38 = 0xfd4;
    m_n3C = 0xfd4;
    m_n40 = 0;
    m_n44 = 0;
    m_n48 = 0;
    m_n4C = 0;
    m_n50 = 0;
    m_n54 = 0;
    m_n58 = 0;
    m_n5C = 0;
    m_n60 = 0;
    m_n64 = 0;
    m_n68 = 0;
    m_n6C = 0;
    m_n70 = 0;
    m_n74 = 0;
    m_n78 = 0;
    m_n28 = 0x6e;
    m_n2C = 0x286;
    m_n30 = 0x62;
    m_n34 = 0x72c;
    m_b8C = 0;
    m_n94 = 0;
    m_n98 = 0;
    m_n9C = 0;
    memset(m_szType, 0, 4);
    strncpy(m_szType, sType, 4);
    g_pExoResMan->SetResObject(pResRef, nResType, this);
    Demand();
    if (m_n10 == 0) {
        g_pExoResMan->Release(this);
        return;
    }
    m_n9C = 1;
}
