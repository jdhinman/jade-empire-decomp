// Function: je_crt_00512d70
// Address:  0x00512d70 (476 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:13:09.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512d70
/*
 * Notes:
 * CVisualEffect::AttachToParentNode attaches a visual effect CAurObject (pObject) to a parent CAurObject (pParent) at the named node (pNodeName), respecting the "OrientationOff" flag from rules 2DA table 7.
 * 
 * Parameters and key fields:
 * - this (CVisualEffect*): m_nAppearanceId (unsigned short at +0x70) is mapped to a 2DA row via g_pRules->GetAppearanceRow(m_nAppearanceId).
 * - pObject (CAurObject*): visual object being attached (vtable+0x8c SetParentLink, +0x90 AttachToParent, +0xe0 SetNodeTransform, +0xe4 GetNodeTransform).
 * - pParent (CAurObject*): optional parent object (vtable+0x180 GetLinkValue(3)).
 * - pNodeName (CExoString*): attachment node name passed via CStr().
 * 
 * Behavior:
 * Looks up integer column "OrientationOff" in (*g_pRules->m_p2DAList)[7] (bounds-checked operator[] asserting at exobase.h line 0x72b if m_nNum <= 7), defaulting nOrientationOff to 0 if absent. If pParent is non-NULL, copies link value 3 onto pObject. If nOrientationOff is non-zero, attaches with mode 3, queries pObject's "root" node transform into local Vector/Quaternion, and resets the "root" orientation to identity Quaternion(1, 0, 0, 0) while preserving position. Otherwise attaches with mode 0.
 * 
 * Codegen notes:
 * Scoped CExoString("OrientationOff") matches the SEH unwind and sete bl check, and its dead 12-byte stack slot is reused by the by-value Quaternion(1, 0, 0, 0) temporary.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnknown;

    CExoString(const char* sSource);
    ~CExoString();

    const char* CStr() const;
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

class C2DAList {
public:
    int m_nField00;
    int m_nNum;
    int m_nAlloc;
    C2DA** m_pElements;

    C2DA* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

class CRules {
public:
    C2DAList* m_p2DAList;

    int GetAppearanceRow(int nAppearanceId);
};

extern CRules* g_pRules;

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    Quaternion(float fw, float fx, float fy, float fz) {
        w = fw;
        x = fx;
        y = fy;
        z = fz;
    }
};

class CAurObject {
public:
    virtual ~CAurObject();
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
    virtual void VFunc34();
    virtual void VFunc38();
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
    virtual void SetParentLink(int nValue);                                      // +0x8c
    virtual void AttachToParent(CAurObject* pParent, const char* sNode, int nMode, int nFlags); // +0x90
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
    virtual void SetNodeTransform(const char* sNode, Vector vPos, Quaternion qOrient); // +0xe0
    virtual void GetNodeTransform(const char* sNode, Vector* pPos, Quaternion* pOrient); // +0xe4
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual int GetLinkValue(int nMode);                                         // +0x180
};

class CVisualEffect {
public:
    unsigned char m_pad00[0x70];
    unsigned short m_nAppearanceId;

    void AttachToParentNode(CAurObject* pObject, CAurObject* pParent, CExoString* pNodeName);
};

void CVisualEffect::AttachToParentNode(CAurObject* pObject, CAurObject* pParent, CExoString* pNodeName) {
    int nRow = g_pRules->GetAppearanceRow(m_nAppearanceId);
    int nOrientationOff;

    bool bNotFound;
    {
        CExoString sColumn("OrientationOff");
        bNotFound = ((*g_pRules->m_p2DAList)[7]->GetINTEntry(nRow, sColumn, &nOrientationOff) == 0);
    }
    if (bNotFound) {
        nOrientationOff = 0;
    }

    if (pParent != NULL) {
        pObject->SetParentLink(pParent->GetLinkValue(3));
    }

    if (nOrientationOff != 0) {
        Quaternion qOrient;
        Vector vPos;
        pObject->AttachToParent(pParent, pNodeName->CStr(), 3, 0);
        pObject->GetNodeTransform("root", &vPos, &qOrient);
        pObject->SetNodeTransform("root", vPos, Quaternion(1.0f, 0.0f, 0.0f, 0.0f));
    } else {
        pObject->AttachToParent(pParent, pNodeName->CStr(), 0, 0);
    }
}
