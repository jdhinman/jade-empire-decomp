// Function: je_crt_004a93c0
// Address:  0x004a93c0 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:27:10.138Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a93c0
/*
 * Notes:
 * CNWSPlaceable::LoadPlaceableResource resolves or allocates the placeable template resource (ResType 0x7fb / "PLA ") via CExoResMan, demands its data, and populates a default localized StrRef from placeables.2da (table 9) if the placeable's display name is empty.
 * 
 * Parameters & Key Offsets:
 * - this (ECX, CNWSPlaceable*): +0x0c m_cTemplateResRef (16-byte CResRef), +0x1c m_pResPlaceable (CResPlaceable*), +0x440 m_sName (CExoLocString, +0x0c m_nStrRef).
 * - CResPlaceable (0x154 B): vtable +0x04 Demand(), +0x8d m_sHeader[4] ("PLA "), +0xa0 m_nAppearance (int).
 * - g_pExoResMan: GetResObject(&m_cTemplateResRef, 0x7fb), SetResObject(&m_cTemplateResRef, 0x7fb, pRes).
 * - g_pResourceTableManager (+0x00 m_pTables): bounds-checked array asserting at ../commoninclude\exobase.h:1835 (0x72b); entry 9 (+0x24) is placeables.2da.
 * 
 * Algorithm & Side Effects:
 * 1. Looks up m_pResPlaceable in CExoResMan for ResType 0x7fb; if missing, allocates a 0x154-byte CResPlaceable, writes "PLA " via strncpy(m_sHeader, "PLA ", 4), and registers it with SetResObject.
 * 2. Calls m_pResPlaceable->Demand() to ensure template data is loaded.
 * 3. Checks if m_sName.GetString(0).IsEmpty(); if empty, queries placeables.2da row m_nAppearance column "StrRef" via GetIntEntry.
 * 4. If found, assigns m_sName.m_nStrRef = nStrRef and clears the override string via SetString("").
 * 
 * Codegen: Caching &m_sName in a local pointer keeps it in ebx (freeing esi for the 2DA table lookup), and scoping CExoString("StrRef") runs ~CExoString() before testing bFound.
 */

#include <string.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* szSource);
    ~CExoString();

    int IsEmpty() const {
        return (!m_sString || m_sString[0] == '\0') ? 1 : 0;
    }
};

struct CResRef {
    unsigned int m_resRef[4];
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CTwoDimArray {
public:
    int GetIntEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class CTwoDimArrayList {
public:
    unsigned char m_pad00[0x04];
    int m_nNumElements;
    int m_nArraySize;
    CTwoDimArray** m_pElements;

    CTwoDimArray* GetAt(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CResourceTableManager {
public:
    CTwoDimArrayList* m_pTables;
};

extern CResourceTableManager* g_pResourceTableManager;

class CResPlaceable {
public:
    unsigned char m_pad04[0x89];
    char m_sHeader[4];
    unsigned char m_pad91[0x0f];
    int m_nAppearance;
    unsigned char m_padA4[0xb0];

    CResPlaceable();
    virtual void VFunc00();
    virtual void Demand();
};

class CExoResMan {
public:
    CResPlaceable* GetResObject(const CResRef* pResRef, int nResType);
    void SetResObject(const CResRef* pResRef, int nResType, CResPlaceable* pRes);
};

extern CExoResMan* g_pExoResMan;

class CExoLocString {
public:
    unsigned char m_pad00[0x0c];
    int m_nStrRef;

    CExoString GetString(int nLanguage);
    void SetString(const char* szValue);
};

class CNWSPlaceable {
public:
    unsigned char m_pad00[0x0c];
    CResRef m_cTemplateResRef;
    CResPlaceable* m_pResPlaceable;
    unsigned char m_pad20[0x420];
    CExoLocString m_sName;

    void LoadPlaceableResource();
};

void CNWSPlaceable::LoadPlaceableResource() {
    m_pResPlaceable = g_pExoResMan->GetResObject(&m_cTemplateResRef, 0x7fb);
    if (!m_pResPlaceable) {
        m_pResPlaceable = new CResPlaceable();
        strncpy(m_pResPlaceable->m_sHeader, "PLA ", 4);
        g_pExoResMan->SetResObject(&m_cTemplateResRef, 0x7fb, m_pResPlaceable);
    }

    m_pResPlaceable->Demand();

    CExoLocString* pName = &m_sName;
    if (pName->GetString(0).IsEmpty()) {
        int nAppearance = m_pResPlaceable->m_nAppearance;
        int nStrRef;
        int bFound;
        {
            CExoString sCol("StrRef");
            bFound = g_pResourceTableManager->m_pTables->GetAt(9)->GetIntEntry(nAppearance, sCol, &nStrRef);
        }
        if (bFound) {
            pName->m_nStrRef = nStrRef;
            pName->SetString("");
        }
    }
}
