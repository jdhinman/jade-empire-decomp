// Function: je_crt_004e51f0
// Address:  0x004e51f0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:54:40.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e51f0
/*
 * Notes:
 * Role & Subsystem:
 * CExoArrayList<S16ByteEntry>::operator= is a copy-assignment instantiation of BioWare's dynamic array container from exobase.h (Engine_Runtime_CRT). It resets the destination logical length and copies each 16-byte entry from the source array via Add().
 * 
 * Parameters & Key Struct Layout:
 * - this (CExoArrayList<S16ByteEntry>*, ecx): Destination 12-byte container (+0x00 m_nNum, +0x04 m_nAllocated, +0x08 m_pElements).
 * - rhs (const CExoArrayList<S16ByteEntry>&): Source container whose elements are copied into *this.
 * - S16ByteEntry: 16-byte element record (stride 0x10).
 * 
 * Algorithm & Side Effects:
 * 1. Resets this->m_nNum = 0 (retaining any already-allocated backing storage).
 * 2. Loops i from 0 to rhs.m_nNum - 1, indexing rhs[i] (which asserts 0 <= i < rhs.m_nNum via AssertFailed(1841, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)) and calling this->Add(rhs[i]).
 * 3. Returns *this.
 * 
 * Compiler Codegen Details:
 * Inlining const operator[] into the copy loop lets MSVC 7.1 (/O2 /G7) strength-reduce the 16-byte element byte offset into edi (incremented by add edi, 0x10 alongside add esi, 0x1) and check test edi, edi / jl for the non-negative bounds guard before calling Add(), matching all 40 instructions with stack_delta == 0.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct S16ByteEntry {
    int m_nData[4];
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Add(const T& elem);
    T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1841, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    CExoArrayList<T>& operator=(const CExoArrayList<T>& rhs);
};

template <class T>
CExoArrayList<T>& CExoArrayList<T>::operator=(const CExoArrayList<T>& rhs) {
    m_nNum = 0;
    for (int i = 0; i < rhs.m_nNum; ++i) {
        Add(rhs[i]);
    }
    return *this;
}

template CExoArrayList<S16ByteEntry>& CExoArrayList<S16ByteEntry>::operator=(const CExoArrayList<S16ByteEntry>&);
