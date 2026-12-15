// Function: je_res_006550e0
// Address:  0x006550e0 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:32:12.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006550e0
/*
 * Notes:
 * CResRef::operator=(const CExoString& sSource) from .\exoresman.cpp (line 0x381 / 897) in Resource_Scripting.cpp (BioWare Aurora resource manager subsystem).
 * 
 * Signature & Parameters:
 * - __thiscall on CResRef (this in ECX, returns CResRef by value via hidden sret pointer at [esp+0x28], const CExoString& sSource at [esp+0x2c], ret 0x8).
 * - CResRef: 16-byte fixed-width resource reference buffer (unsigned char m_resRef[16]), zero-padded and ASCII-uppercased.
 * - CExoBase+0x08: CExoDebug* m_pDebug (global error logger via g_pExoBase).
 * 
 * Algorithm & Side Effects:
 * 1. Queries nLen = sSource.GetLength() and zero-fills all 16 bytes of m_resRef.
 * 2. If nLen > 0:
 *    - If nLen > 16, formats a truncation warning into a local 12-byte CExoString under SEH state 0 ("String (%s) passed into CResRef is being truncated") and logs it via g_pExoBase->m_pDebug->WriteToErrorFile(0x381, ".\\exoresman.cpp", sWarning.CStr()).
 *    - Fetches szSrc = sSource.CStr() and copies min(nLen, 16) bytes into m_resRef via inline rep movsd / rep movsb.
 *    - Uppercases any lowercase ASCII letters ('a'..'z', checked as unsigned > 0x60 && < 0x7b) in-place by subtracting 0x20.
 * 3. Copies *this (16 bytes) into the hidden sret return slot and returns it.
 * 
 * Codegen Details:
 * - Evaluating sSource.CStr() into a local pointer before memcpy keeps nLen in ebp across the entire function and matches MSVC 7.1's shrink-wrapped push/pop edi around the non-empty branch.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nCategory;

    CExoString();
    ~CExoString();

    unsigned int GetLength() const;
    const char* CStr() const;
    void Format(const char* szFormat, ...);
};

class CExoDebug {
public:
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CResRef {
public:
    unsigned char m_resRef[16];

    CResRef operator=(const CExoString& sSource);
};

CResRef CResRef::operator=(const CExoString& sSource) {
    unsigned int nLen = sSource.GetLength();
    memset(m_resRef, 0, 16);

    if (nLen > 0) {
        if (nLen > 16) {
            CExoString sWarning;
            sWarning.Format("String (%s) passed into CResRef is being truncated", sSource.CStr());
            CExoDebug* pDebug = g_pExoBase->m_pDebug;
            pDebug->WriteToErrorFile(0x381, ".\\exoresman.cpp", sWarning.CStr());
        }

        const char* szSrc = sSource.CStr();
        memcpy(m_resRef, szSrc, (nLen > 16) ? 16 : nLen);

        for (unsigned int i = 0; i < ((nLen > 16) ? 16 : nLen); ++i) {
            if (m_resRef[i] > 0x60 && m_resRef[i] < 0x7b) {
                m_resRef[i] -= 0x20;
            }
        }
    }

    return *this;
}
