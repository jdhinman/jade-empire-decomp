// Function: je_anim_004e5fe0
// Address:  0x004e5fe0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:25:27.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e5fe0
/*
 * Notes:
 * Accessor for an embedded sub-object: the owner keeps a pointer at +0x1c and the accessor returns that pointer +0xe0 (the sub-object lives 0xe0 bytes into the allocation). When the pointer is null the code raises a BioWare ExoAssert: g_pExoApp is a global pointer, its debug logger sits at +0x8, and Assert is a __thiscall taking (line, file, expression) with the line 0x154 (340) pushed last. The pointer is re-read after the assert call because the call may clobber memory; the +0xe0 adjustment compiles to add eax,0xe0 rather than lea in this position. Useful for modders: this is the safe way to reach the sub-object, and the assert text names the accessor and the static resource object.
 */

#include "je_common.h"

struct CExoDebug
{
    void Assert(int nLine, const char* pszFile, const char* pszExpr);
};

struct CExoApp
{
    int        m_nUnused0;
    int        m_nUnused4;
    CExoDebug* m_pDebug;      // +0x8
};

extern CExoApp* g_pExoApp;

struct CObjectData
{
    char m_unused[0xe0];
};

struct CObject
{
    char         m_unused0[0x1c];
    CObjectData* m_pData;     // +0x1c

    CObjectData* GetData();
};

CObjectData* CObject::GetData()
{
    if (!m_pData)
        g_pExoApp->m_pDebug->Assert(0x154, "c:\\backup\\bioware\\jadepc\\warriors\\", "CObject::GetData() Static CResObject");
    return (CObjectData*)((char*)m_pData + 0xe0);
}
