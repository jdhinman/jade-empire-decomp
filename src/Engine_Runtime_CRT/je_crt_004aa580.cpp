// Function: je_crt_004aa580
// Address:  0x004aa580 (466 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:05:37.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004aa580
/*
 * Notes:
 * CServerCreature::LaunchProjectile spawns and launches a server-side combat projectile configured from 2DA table index 13 (combat/attack definitions).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CServerCreature*`): firing creature; `m_idSelf` (`uint32_t` at `+0x08`) is assigned as the projectile creator.
 * - Stack arguments (`ret 0x1c`, 7 dwords): `nAttackRow` (`+0x04`), `vOrigin` (`Vector3` by value, `+0x08..+0x10`), `oidTarget` (`+0x14`), `nAttackType` (`+0x18`), `nAttackSubType` (`+0x1c`).
 * - `CServerProjectile` fields initialized: `m_nAttackRow` (`+0x2ec`), `m_oidTarget` (`+0x2fc`), `m_oidCreator` (`+0x374`), two invalid-object sentinel slots (`+0x378`, `+0x37c` set to `0xffffffff`), `m_nAttackType` (`+0x3a8`), and `m_nAttackSubType` (`+0x3ac`).
 * 
 * Algorithm & Edge Cases:
 * - Reads the `"Projectile"` integer column from `(*g_pRules->m_p2DArrays)[13]` (with inlined bounds check asserting `exobase.h` line 1835). If `nProjectileId == 0`, returns early without allocating.
 * - Allocates a projectile via `g_pAppManager->m_pServerExoApp->CreateProjectile()`; if null, returns early.
 * - Populates creator/target/attack metadata, queries `"Speed"` and `"Range"` float columns via `g_pRules->Get2DArrays()->Get2DA(13)->GetFLOATEntry(...)`, calls `pProjectile->Launch(...)`, and activates it via vtable slot `+0xac`.
 * 
 * Codegen Notes:
 * - 12-byte `CExoString` objects across three scoped lookups produce a 3-state SEH unwind frame (`sub esp, 0x1c`), with MSVC reusing dead parameter slots (`nAttackRow`, `nAttackType`) for `fRange` and `fSpeed`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoStringObj(const char* szSource);
    ~CExoStringObj();
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoStringObj& sColumn, int* pnValue);
    int GetFLOATEntry(int nRow, const CExoStringObj& sColumn, float* pfValue);
};

class C2DAManager {
public:
    unsigned char m_pad00[0x4];
    int m_nCount;
    int m_nAllocated;
    C2DA** m_pElements;

    C2DA*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    C2DA* Get2DA(int nIndex);
};

class CRules {
public:
    C2DAManager* m_p2DArrays;

    C2DAManager* Get2DArrays() { return m_p2DArrays; }
};

extern CRules* g_pRules;

class CServerProjectile {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42();
    virtual void Activate();

    unsigned char m_pad04[0x2e8];
    int m_nAttackRow;
    unsigned char m_pad2f0[0xc];
    uint32_t m_oidTarget;
    unsigned char m_pad300[0x74];
    uint32_t m_oidCreator;
    uint32_t m_oidField378;
    uint32_t m_oidField37c;
    unsigned char m_pad380[0x28];
    int m_nAttackType;
    int m_nAttackSubType;

    void Launch(int nProjectileId, const uint32_t& oidCreator, Vector3 vOrigin, const uint32_t& oidTarget, float fSpeed, float fRange);
};

class CServerExoApp {
public:
    CServerProjectile* CreateProjectile();
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CServerCreature {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_idSelf;

    void LaunchProjectile(int nAttackRow, Vector3 vOrigin, uint32_t oidTarget, int nAttackType, int nAttackSubType);
};

void CServerCreature::LaunchProjectile(int nAttackRow, Vector3 vOrigin, uint32_t oidTarget, int nAttackType, int nAttackSubType) {
    int nProjectileId = 0;
    {
        CExoStringObj sCol("Projectile");
        C2DA* p2DA = (*g_pRules->m_p2DArrays)[13];
        p2DA->GetINTEntry(nAttackRow, sCol, &nProjectileId);
    }
    if (nProjectileId != 0) {
        CServerProjectile* pProjectile = g_pAppManager->m_pServerExoApp->CreateProjectile();
        if (pProjectile != 0) {
            pProjectile->m_oidCreator = m_idSelf;
            pProjectile->m_oidTarget = oidTarget;
            pProjectile->m_oidField378 = 0xffffffff;
            pProjectile->m_oidField37c = 0xffffffff;
            pProjectile->m_nAttackType = nAttackType;
            pProjectile->m_nAttackSubType = nAttackSubType;
            pProjectile->m_nAttackRow = nAttackRow;

            float fSpeed = 0.0f;
            float fRange = 0.0f;
            {
                CExoStringObj sSpeed("Speed");
                g_pRules->Get2DArrays()->Get2DA(13)->GetFLOATEntry(nAttackRow, sSpeed, &fSpeed);
            }
            {
                CExoStringObj sRange("Range");
                g_pRules->Get2DArrays()->Get2DA(13)->GetFLOATEntry(nAttackRow, sRange, &fRange);
            }

            pProjectile->Launch(nProjectileId, m_idSelf, vOrigin, oidTarget, fSpeed, fRange);
            pProjectile->Activate();
        }
    }
}
