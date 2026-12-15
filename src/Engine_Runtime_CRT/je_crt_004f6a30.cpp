// Function: je_crt_004f6a30
// Address:  0x004f6a30 (468 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:08:00.124Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6a30
/*
 * Notes:
 * CClientArea::UnloadArea(int nFlags) tears down client-side area state and unregisters area key tables when leaving or resetting a loaded level.
 * 
 * Layout & Parameters:
 * - this (ECX): CClientArea instance. Key fields: +0x300 m_pVisualObject (virtual dtor at vtable+0x04), +0x368..+0x373 m_aSubObjects (CExoArrayList: m_nCount at +0x368, m_nAllocated at +0x36C, m_pElements at +0x370), +0x378 m_nAreaIndex, +0x380 m_bAreaLoaded, +0x39C m_pExtraObject (virtual dtor at vtable+0x00), +0x3A8 m_nLastActiveIndex, +0x3AC m_nCurrentActiveIndex.
 * - nFlags: forwarded to CClientAreaBase::UnloadAreaBase.
 * 
 * Behavior:
 * Calls UnloadAreaBase(nFlags), resets both active indices to -1, then iterates m_aSubObjects via GetCount() and bounds-checked operator[] (asserting at ../commoninclude\exobase.h:1835 via g_pExoBase->m_pDebug), deleting each non-null entry and freeing the array. Deletes and nulls m_pVisualObject and m_pExtraObject. If g_pClientExoApp->m_pWorldModule (+0xAC), m_bAreaLoaded, and m_nAreaIndex >= 0 hold, indexes the 0xBC-byte area table entry at +0x0C->+0x4C, reads its CResRef at +0x9C, prepends "HD0:\Data\", and calls g_pExoResMan->RemoveAreaKeyTable(sPath) before clearing m_bAreaLoaded.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) allocates 0x24 bytes for three 12-byte CExoString objects with three EH states; inline GetCount() preserves the pre-loop mov/cmp and loop alignment nop.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolIndex;

    CExoString(const char* szSource);
    ~CExoString();
    CExoString operator+(const CExoString& sOther) const;
    CExoString& operator=(const CExoString& sOther);
};

struct CExoResRef {
    char m_resRef[16];
    const char* GetResRefStr() const;
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoResMan {
    void RemoveAreaKeyTable(const CExoString& sTablePath);
};

extern CExoResMan* g_pExoResMan;

struct CAreaTableEntry {
    unsigned char m_pad00[0x9c];
    CExoResRef m_resRef;
    unsigned char m_padAC[0x10];
}; // size = 0xbc (188 bytes)

struct CAreaTable {
    unsigned char m_pad00[0x4c];
    CAreaTableEntry* m_pEntries;
};

struct CWorldModule {
    unsigned char m_pad00[0x0c];
    CAreaTable* m_pAreaTable;
};

struct CClientExoApp {
    unsigned char m_pad00[0xac];
    CWorldModule* m_pWorldModule;
};

extern CClientExoApp* g_pClientExoApp;

class CAreaSubObject {
public:
    virtual ~CAreaSubObject();
};

class CAreaVisualObject {
public:
    virtual void VFunc00();
    virtual ~CAreaVisualObject();
};

class CAreaExtraObject {
public:
    virtual ~CAreaExtraObject();
};

template <typename T>
struct CExoArrayListChecked {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    int GetCount() const { return m_nCount; }
    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", NULL);
        }
        return m_pElements[nIndex];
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

class CClientAreaBase {
public:
    void UnloadAreaBase(int nFlags);
};

class CClientArea : public CClientAreaBase {
public:
    unsigned char m_pad00[0x300];
    CAreaVisualObject* m_pVisualObject;
    unsigned char m_pad304[0x64];
    CExoArrayListChecked<CAreaSubObject*> m_aSubObjects;
    unsigned char m_pad374[0x04];
    int m_nAreaIndex;
    unsigned char m_pad37C[0x04];
    int m_bAreaLoaded;
    unsigned char m_pad384[0x18];
    CAreaExtraObject* m_pExtraObject;
    unsigned char m_pad3A0[0x08];
    int m_nLastActiveIndex;
    int m_nCurrentActiveIndex;

    void UnloadArea(int nFlags);
};

void CClientArea::UnloadArea(int nFlags) {
    UnloadAreaBase(nFlags);

    m_nLastActiveIndex = -1;
    m_nCurrentActiveIndex = -1;

    for (int i = 0; i < m_aSubObjects.GetCount(); ++i) {
        CAreaSubObject* pSubObj = m_aSubObjects[i];
        if (pSubObj != NULL) {
            delete pSubObj;
        }
    }

    m_aSubObjects.Clear();

    if (m_pVisualObject != NULL) {
        delete m_pVisualObject;
    }
    m_pVisualObject = NULL;

    if (m_pExtraObject != NULL) {
        delete m_pExtraObject;
    }
    m_pExtraObject = NULL;

    if (g_pClientExoApp->m_pWorldModule != NULL && m_bAreaLoaded != 0 && m_nAreaIndex >= 0) {
        CExoString sPath("HD0:\\Data\\");
        CExoString sAreaName(g_pClientExoApp->m_pWorldModule->m_pAreaTable->m_pEntries[m_nAreaIndex].m_resRef.GetResRefStr());
        sPath = sPath + sAreaName;
        g_pExoResMan->RemoveAreaKeyTable(sPath);
    }

    m_bAreaLoaded = 0;
}
