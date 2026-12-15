// Function: je_anim_004fefa0
// Address:  0x004fefa0 (450 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:51:02.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fefa0
/*
 * Notes:
 * Serializes active skeleton animation states to a GFF structure (`CSkeletonAnimController::SaveAnimState`, `__thiscall`, args `CResGFF* pGFF`, `CResStruct* pStruct`).
 * 
 * Algorithm & GFF layout:
 * - Constructs an unused local `CExoString` (SEH state `0`), two 4-byte `CResStruct` handles (`animStruct`, `entryStruct`, initialized to `-1`), and an 8-byte `CResList` handle (`baseList`, initialized to `-1, -1`).
 * - Calls `pGFF->AddStruct(&animStruct, pStruct, "AnimState", 0)` (`0x652490`) and verifies `m_pAnimPlayer != 0` (`this+0x40`).
 * - Calls `pGFF->AddList(&baseList, &animStruct, "Base")` (`0x6523f0`).
 * - Loops `i = 0 .. m_pAnimPlayer->GetNumAnims() - 1` (vtable `+0x34`):
 *   - Adds a struct entry via `pGFF->AddStructToList(&entryStruct, &baseList, 0)` (`0x651140`), breaking on failure.
 *   - Queries `(pszName, fTime, nParam, nFlags, fSpeed)` via `m_pAnimPlayer->GetAnimInfo(...)` (vtable `+0x38`).
 *   - Writes non-default fields only: `"Name"` (`CResRef`, `0x652760`) if `CResRef(pszName) != CResRef("")` (`0x654f60`), `"Time"` (`float`, `0x652710`) if `fTime != 0.0f`, `"Speed"` (`float`, `0x652710`) if `fSpeed != 0.0f`, and `"Flags"` (`DWORD`, `0x652650`) if `nFlags != 0`.
 * - Destroys the local `CExoString` (`0x5a1a50`) before returning.
 * 
 * Codegen notes:
 * - `CResRef` uses 4x32-bit storage so VC7.1 `/GS` omits a stack cookie; declaring the loop output variables at function scope reproduces the exact `0x50`-byte local frame and initialization order.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    unsigned int m_nData[4];

    CResRef(const char* pszName);
    int operator==(const CResRef& other) const;
};

struct CResStruct {
    int m_nStructId;

    CResStruct() {
        m_nStructId = -1;
    }
};

struct CResList {
    int m_nListId;
    int m_nReserved;

    CResList() {
        m_nListId = -1;
        m_nReserved = -1;
    }
};

class CResGFF {
public:
    int AddStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* pszLabel, unsigned int nType);
    int AddList(CResList* pOutList, CResStruct* pParent, const char* pszLabel);
    int AddStructToList(CResStruct* pOutStruct, CResList* pList, unsigned int nType);
    int WriteFieldCResRef(CResStruct* pStruct, const CResRef& resRef, const char* pszLabel);
    int WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* pszLabel);
    int WriteFieldDWORD(CResStruct* pStruct, unsigned int nValue, const char* pszLabel);
};

class CAnimPlayer {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual int GetNumAnims(); // vtable +0x34
    virtual void GetAnimInfo(int nIndex, const char** ppszName, float* pfTime, int* pnParam, unsigned int* pnFlags, float* pfSpeed); // vtable +0x38
};

class CSkeletonAnimController {
public:
    unsigned char m_pad00[0x40];
    CAnimPlayer* m_pAnimPlayer;

    void SaveAnimState(CResGFF* pGFF, CResStruct* pStruct);
};

void CSkeletonAnimController::SaveAnimState(CResGFF* pGFF, CResStruct* pStruct) {
    CExoString sUnused;
    int nParam;
    unsigned int nFlags;
    const char* pszName;
    float fSpeed;
    float fTime;
    CResStruct animStruct;
    CResStruct entryStruct;
    CResList baseList;

    if (pGFF->AddStruct(&animStruct, pStruct, "AnimState", 0) && m_pAnimPlayer != 0) {
        if (pGFF->AddList(&baseList, &animStruct, "Base")) {
            for (int i = 0; i < m_pAnimPlayer->GetNumAnims(); ++i) {
                if (!pGFF->AddStructToList(&entryStruct, &baseList, 0)) {
                    break;
                }

                m_pAnimPlayer->GetAnimInfo(i, &pszName, &fTime, &nParam, &nFlags, &fSpeed);

                CResRef resEmpty("");
                CResRef resName(pszName);
                if (!(resName == resEmpty)) {
                    pGFF->WriteFieldCResRef(&entryStruct, resName, "Name");
                }
                if (fTime != 0.0f) {
                    pGFF->WriteFieldFLOAT(&entryStruct, fTime, "Time");
                }
                if (fSpeed != 0.0f) {
                    pGFF->WriteFieldFLOAT(&entryStruct, fSpeed, "Speed");
                }
                if (nFlags != 0) {
                    pGFF->WriteFieldDWORD(&entryStruct, nFlags, "Flags");
                }
            }
        }
    }
}
