// Function: je_crt_00653c70
// Address:  0x00653c70 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:37:33.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653c70
/*
 * Notes:
 * CExoString::operator+(const CExoString& sString) const (BioWare Aurora Engine string concatenation operator, Engine_Runtime_CRT.cpp).
 * 
 * Role & Layout:
 * Concatenates two CExoString instances and returns a new CExoString by value (hidden return-value pointer in stack arg 0, rhs const reference in stack arg 1, this in ECX). CExoString is 12 bytes: m_sString (char*, +0x00), m_nBufferLength (unsigned int, +0x04), and m_nPoolId (int, +0x08). Construction initializes m_nPoolId via an inline one-shot pool-override helper checking g_nNextExoStringPoolFlag == 1 (clearing it to 0 and returning g_nNextExoStringPoolId, else -1).
 * 
 * Algorithm & Edge Cases:
 * Constructs local CExoString sReturn with SEH unwinding, then computes sString.GetLength() followed by this->GetLength() (0 for NULL buffers). If both lengths are 0, returns empty sReturn immediately with the ~CExoString delete[] check elided. If only one side is non-empty, allocates len + 1 bytes and copies via strcpy. If both are non-empty, allocates nLeft + nRight + 1 bytes, copies m_sString via strcpy, and appends sString.m_sString via intrinsic strcat.
 * 
 * Codegen:
 * Defining the non-inlined copy constructor in the same TU lets MSVC 7.1 prove sReturn.m_sString is unmodified across the return copy, keeping it live in ESI/EBP for ~CExoString() cleanup.
 */

#include <string.h>

extern int g_nNextExoStringPoolFlag;
extern int g_nNextExoStringPoolId;
extern int g_nTotalExoStringBytes;

static int GetNextExoStringPoolId() {
    if (g_nNextExoStringPoolFlag == 1) {
        int id = g_nNextExoStringPoolId;
        g_nNextExoStringPoolFlag = 0;
        return id;
    }
    return -1;
}

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString() {
        m_sString = 0;
        m_nBufferLength = 0;
        m_nPoolId = GetNextExoStringPoolId();
    }

    __declspec(noinline) CExoString(const CExoString& sSource) {
        m_sString = 0;
        m_nBufferLength = 0;
        m_nPoolId = GetNextExoStringPoolId();
        if (sSource.m_sString != 0) {
            int nLen = (int)strlen(sSource.m_sString);
            if (nLen > 0) {
                if (0x12c0000 - g_nTotalExoStringBytes >= nLen + 1) {
                    m_nBufferLength = nLen + 1;
                    m_sString = new char[m_nBufferLength];
                    memcpy(m_sString, sSource.m_sString, m_nBufferLength);
                }
            }
        }
    }

    ~CExoString() {
        if (m_sString != 0) {
            delete[] m_sString;
        }
    }

    int GetLength() const {
        if (m_sString != 0) {
            return (int)strlen(m_sString);
        }
        return 0;
    }

    CExoString operator+(const CExoString& sString) const;
};

CExoString CExoString::operator+(const CExoString& sString) const {
    CExoString sReturn;
    int nRightLength = sString.GetLength();
    int nLeftLength = GetLength();

    if (nRightLength == 0) {
        if (nLeftLength == 0) {
            return sReturn;
        }
        sReturn.m_nBufferLength = nLeftLength + 1;
        sReturn.m_sString = new char[sReturn.m_nBufferLength];
        strcpy(sReturn.m_sString, m_sString);
        return sReturn;
    } else if (nLeftLength == 0) {
        sReturn.m_nBufferLength = nRightLength + 1;
        sReturn.m_sString = new char[sReturn.m_nBufferLength];
        strcpy(sReturn.m_sString, sString.m_sString);
        return sReturn;
    }

    sReturn.m_nBufferLength = nLeftLength + nRightLength + 1;
    sReturn.m_sString = new char[sReturn.m_nBufferLength];
    strcpy(sReturn.m_sString, m_sString);
    strcat(sReturn.m_sString, sString.m_sString);
    return sReturn;
}
