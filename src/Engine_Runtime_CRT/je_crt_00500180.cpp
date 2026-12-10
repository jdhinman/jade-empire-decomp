// Function: je_crt_00500180
// Address:  0x00500180 (1690 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:02:38.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500180
/*
 * Notes:
 * CCreatureAppearance::SaveAnimState serializes the active animation state of a creature's Head, Weapon, and Base model parts into a GFF "AnimState" substructure for save-game persistence.
 * 
 * Parameters & Key Struct Fields:
 * - this (CCreatureAppearance*):
 *   - +0x40: CAnimPart* m_pBaseModel (body/base model animation controller).
 *   - +0x90: CAnimPart* m_pHeadModel (head model animation controller).
 *   - +0x94: CAnimPart* m_pWeaponModel (weapon model animation controller).
 *   - Each CAnimPart virtual interface exposes GetAnimCount (+0x34), GetAnimEntry (+0x38), GetPosition (+0xf0), and GetOrientation (+0xf8).
 * - pRes (CResGFF*): target GFF archive writer supporting AddStruct, AddList, AddListElement, WriteVector, WriteQuaternion, WriteFieldCResRef, WriteFieldFLOAT, and WriteFieldDWORD.
 * - pParentStruct (CResStruct*): parent creature GFF struct into which the "AnimState" child struct is inserted.
 * 
 * Algorithm & Edge Cases:
 * 1. Constructs a local CExoString guarded by SEH unwind and adds the "AnimState" struct (type 0) to pParentStruct; returns early on GFF allocation failure.
 * 2. Processes three model parts sequentially in exact order: Head (m_pHeadModel), Weapon (m_pWeaponModel), and Base (m_pBaseModel).
 * 3. For each non-null part with GetAnimCount() > 0:
 *    - Adds the corresponding GFF list ("Head", "Weapon", or "Base"), returning early on failure.
 *    - Queries GetPosition(&vPos) and GetOrientation(&qOrient) and writes them with default comparison values (0, 0, 0) and identity quaternion (1, 0, 0, 0) under "<Part>Pos" and "<Part>Orient".
 *    - Iterates i = 0 .. GetAnimCount() - 1, adding a list element struct (type 0) and reading GetAnimEntry(i, &sName, &fTime, &nUnk, &nFlags, &fSpeed).
 *    - If bit 0x20 of nFlags is clear, sets bit 0x4000 (or BYTE PTR [esp+0x15], 0x40) before serialization.
 *    - Conditionally writes "Name" (when CResRef(sName) != CResRef("")), "Time" (when fTime != 0.0f), "Speed" (when fSpeed != 0.0f), and "Flags" (when nFlags != 0).
 * 
 * Compiler Codegen Notes:
 * - CQuaternion initializes fields in reverse order (z, y, x, w) inside the constructor body to match the exact store order (0, 0, 0, 1.0f).
 * - CResRef uses 32-bit word storage (uint32_t m_nData[4]) to avoid /GS buffer cookies and marks its constructor/equality operator throw() so MSVC 7.1 packs the CResRef temporaries across all three loops into the exact 0x7c frame.
 * - Passing sName by const char*& into __forceinline WriteFieldCResRefDefault delays loading sName until after CResRef("") construction, keeping ebp=-1 intact across all three loops.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    CVector(float fx, float fy, float fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
    CQuaternion(float fw, float fx, float fy, float fz) {
        z = fz;
        y = fy;
        x = fx;
        w = fw;
    }
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    uint32_t m_nData[4];

    CResRef(const char* sName) throw();
    int operator==(const CResRef& rhs) const throw();
};

struct CResStruct {
    int m_nStructIdx;

    CResStruct() : m_nStructIdx(-1) {}
};

struct CResList {
    int m_nListIdx;
    int m_nElemIdx;

    CResList() : m_nListIdx(-1), m_nElemIdx(-1) {}
};

class CResGFF {
public:
    int AddStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* sLabel, int nType);
    int AddList(CResList* pOutList, CResStruct* pParent, const char* sLabel);
    int AddListElement(CResStruct* pOutStruct, CResList* pList, int nType);
    int WriteFieldCResRef(CResStruct* pStruct, const CResRef* pVal, const char* sLabel);
    int WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* sLabel);
    int WriteFieldDWORD(CResStruct* pStruct, uint32_t nVal, const char* sLabel);
    int WriteVector(CResStruct* pStruct, const CVector* pVal, const char* sLabel, const CVector* pDefault);
    int WriteQuaternion(CResStruct* pStruct, const CQuaternion* pVal, const char* sLabel, const CQuaternion* pDefault);

    __forceinline void WriteFieldCResRefDefault(CResStruct* pStruct, const char*& sVal, const char* sLabel) {
        CResRef resEmpty("");
        CResRef resVal(sVal);
        if (!(resVal == resEmpty)) {
            WriteFieldCResRef(pStruct, &resVal, sLabel);
        }
    }

    void WriteFieldFLOATDefault(CResStruct* pStruct, float fVal, const char* sLabel, float fDefault) {
        if (fVal != fDefault) {
            WriteFieldFLOAT(pStruct, fVal, sLabel);
        }
    }

    void WriteFieldDWORDDefault(CResStruct* pStruct, uint32_t nVal, const char* sLabel, uint32_t nDefault) {
        if (nVal != nDefault) {
            WriteFieldDWORD(pStruct, nVal, sLabel);
        }
    }
};

class CAnimPart {
public:
    virtual ~CAnimPart();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual int GetAnimCount();
    virtual void GetAnimEntry(int nIdx, const char** pName, float* pTime, int* pUnk, uint32_t* pFlags, float* pSpeed);
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void GetPosition(CVector* pOutPos);
    virtual void VFuncF4();
    virtual void GetOrientation(CQuaternion* pOutOrient);
};

class CCreatureAppearance {
public:
    int m_nPad00[16];
    CAnimPart* m_pBaseModel;
    int m_nPad44[19];
    CAnimPart* m_pHeadModel;
    CAnimPart* m_pWeaponModel;

    void SaveAnimState(CResGFF* pRes, CResStruct* pParentStruct);
};

void CCreatureAppearance::SaveAnimState(CResGFF* pRes, CResStruct* pParentStruct) {
    CExoString sTemp;
    CResStruct stAnimState;
    CResStruct stAnimEntry;
    CResList listHead;
    CResList listWeapon;
    CResList listBase;
    CVector vPos;
    CQuaternion qOrient;
    const char* sName;
    float fTime;
    int nUnk;
    uint32_t nFlags;
    float fSpeed;

    if (!pRes->AddStruct(&stAnimState, pParentStruct, "AnimState", 0)) {
        return;
    }

    if (m_pHeadModel != 0 && m_pHeadModel->GetAnimCount() > 0) {
        if (!pRes->AddList(&listHead, &stAnimState, "Head")) {
            return;
        }
        m_pHeadModel->GetPosition(&vPos);
        pRes->WriteVector(&stAnimState, &vPos, "HeadPos", &CVector(0.0f, 0.0f, 0.0f));
        m_pHeadModel->GetOrientation(&qOrient);
        pRes->WriteQuaternion(&stAnimState, &qOrient, "HeadOrient", &CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));

        for (int i = 0; i < m_pHeadModel->GetAnimCount(); i++) {
            if (!pRes->AddListElement(&stAnimEntry, &listHead, 0)) {
                return;
            }
            m_pHeadModel->GetAnimEntry(i, &sName, &fTime, &nUnk, &nFlags, &fSpeed);
            if ((nFlags & 0x20) == 0) {
                nFlags |= 0x4000;
            }
            pRes->WriteFieldCResRefDefault(&stAnimEntry, sName, "Name");
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldDWORDDefault(&stAnimEntry, nFlags, "Flags", 0);
        }
    }

    if (m_pWeaponModel != 0 && m_pWeaponModel->GetAnimCount() > 0) {
        if (!pRes->AddList(&listWeapon, &stAnimState, "Weapon")) {
            return;
        }
        m_pWeaponModel->GetPosition(&vPos);
        pRes->WriteVector(&stAnimState, &vPos, "WeaponPos", &CVector(0.0f, 0.0f, 0.0f));
        m_pWeaponModel->GetOrientation(&qOrient);
        pRes->WriteQuaternion(&stAnimState, &qOrient, "WeaponOrient", &CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));

        for (int i = 0; i < m_pWeaponModel->GetAnimCount(); i++) {
            if (!pRes->AddListElement(&stAnimEntry, &listWeapon, 0)) {
                return;
            }
            m_pWeaponModel->GetAnimEntry(i, &sName, &fTime, &nUnk, &nFlags, &fSpeed);
            if ((nFlags & 0x20) == 0) {
                nFlags |= 0x4000;
            }
            pRes->WriteFieldCResRefDefault(&stAnimEntry, sName, "Name");
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldDWORDDefault(&stAnimEntry, nFlags, "Flags", 0);
        }
    }

    if (m_pBaseModel != 0 && m_pBaseModel->GetAnimCount() > 0) {
        if (!pRes->AddList(&listBase, &stAnimState, "Base")) {
            return;
        }
        m_pBaseModel->GetPosition(&vPos);
        pRes->WriteVector(&stAnimState, &vPos, "BasePos", &CVector(0.0f, 0.0f, 0.0f));
        m_pBaseModel->GetOrientation(&qOrient);
        pRes->WriteQuaternion(&stAnimState, &qOrient, "BaseOrient", &CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));

        for (int i = 0; i < m_pBaseModel->GetAnimCount(); i++) {
            if (!pRes->AddListElement(&stAnimEntry, &listBase, 0)) {
                return;
            }
            m_pBaseModel->GetAnimEntry(i, &sName, &fTime, &nUnk, &nFlags, &fSpeed);
            if ((nFlags & 0x20) == 0) {
                nFlags |= 0x4000;
            }
            pRes->WriteFieldCResRefDefault(&stAnimEntry, sName, "Name");
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOATDefault(&stAnimEntry, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldDWORDDefault(&stAnimEntry, nFlags, "Flags", 0);
        }
    }
}
