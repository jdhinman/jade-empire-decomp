// Function: je_game_00654410
// Address:  0x00654410 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:59:51.007Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654410
/*
 * Notes:
 * CExoString::Right in BioWare_GameLogic.cpp is a __thiscall const method returning a new CExoString by value containing the rightmost nCount characters of the receiver string.
 * 
 * Parameters:
 * - this (const CExoString*): source string (m_sString at +0x0, m_nBufferLength at +0x4, m_nStringId at +0x8).
 * - nCount (int): number of trailing characters to extract.
 * - Return value (CExoString, via hidden return pointer): newly constructed substring, or an empty CExoString on invalid/empty inputs.
 * 
 * Algorithm & Edge Cases:
 * 1. Default-constructs local sResult (setting m_sString = NULL, m_nBufferLength = 0, and initializing m_nStringId from g_nExoStringDefaultId if g_bExoStringCustomInit == 1, else -1).
 * 2. If m_sString == NULL, returns empty sResult immediately.
 * 3. Computes nLen = strlen(m_sString). If nCount < 0 or nLen == 0, returns empty sResult.
 * 4. Clamps nCount to nLen if (unsigned int)nCount > nLen.
 * 5. Allocates sResult.m_sString = new char[nCount + 1], sets m_nBufferLength = nCount + 1, copies nCount bytes from m_sString + (nLen - nCount) via intrinsic memcpy, null-terminates at index nCount, copies sResult to the return slot, and deletes sResult.m_sString on exit.
 * 
 * Codegen:
 * Defining CExoString's copy constructor in the same TU enables MSVC 7.1 /O2 /G7 /EHsc to prove sResult.m_sString remains NULL across all three early-return copy constructions, eliminating ~CExoString() cleanup on those paths.
 */

#include <string.h>

extern int g_bExoStringCustomInit;
extern int g_nExoStringDefaultId;

template <class CharT>
class CExoStringT
{
public:
    CharT* m_sString;
    unsigned int m_nBufferLength;
    int m_nStringId;

    CExoStringT()
    {
        m_sString = NULL;
        m_nBufferLength = 0;
        int nId;
        if (g_bExoStringCustomInit == 1)
        {
            nId = g_nExoStringDefaultId;
            g_bExoStringCustomInit = 0;
        }
        else
        {
            nId = -1;
        }
        m_nStringId = nId;
    }

    __declspec(noinline) CExoStringT(const CExoStringT& sSource)
    {
        if (sSource.m_sString && sSource.m_nBufferLength > 0)
        {
            m_nBufferLength = sSource.m_nBufferLength;
            m_sString = new CharT[m_nBufferLength];
            memcpy(m_sString, sSource.m_sString, m_nBufferLength);
        }
        else
        {
            m_sString = NULL;
            m_nBufferLength = 0;
        }
        m_nStringId = sSource.m_nStringId;
    }

    ~CExoStringT()
    {
        if (m_sString)
        {
            delete[] m_sString;
        }
    }
};

typedef CExoStringT<char> CExoString;

class CExoStringReader
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nStringId;

    CExoString Right(int nCount) const;
};

CExoString CExoStringReader::Right(int nCount) const
{
    CExoString sResult;
    if (m_sString == NULL)
    {
        return sResult;
    }

    unsigned int nLen = strlen(m_sString);
    if (nCount < 0)
    {
        return sResult;
    }
    if (nLen == 0)
    {
        return sResult;
    }
    if ((unsigned int)nCount > nLen)
    {
        nCount = nLen;
    }

    sResult.m_nBufferLength = nCount + 1;
    sResult.m_sString = new char[sResult.m_nBufferLength];
    memcpy(sResult.m_sString, m_sString + (nLen - nCount), nCount);
    sResult.m_sString[nCount] = 0;
    return sResult;
}
