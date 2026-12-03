// Function: je_crt_00653380
// Address:  0x00653380 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:58:18.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653380
/*
 * Notes:
 * CClass653380::CClass653380 (0x00653380, 248 bytes) constructs a container/manager object holding a 12-byte CExoString at +0x00, two 32-bit state fields at +0x0c and +0x10, and a CExoArrayList<void*> at +0x14 (m_nNum at +0x14, m_nAlloc at +0x18, m_pData at +0x1c). After constructing m_sName (EH state 0) and zero-initializing m_arrItems (EH state 1), it sets m_nField10 to 1 and runs a 6-iteration loop appending nullptr entries via inlined CExoArrayList<void*>::Add(0). Each iteration checks m_nNum > m_nAlloc (formatting an error CExoString at line 0x77c and invoking imported Win32 MessageBoxA with MB_ICONERROR | MB_SYSTEMMODAL 0x1010 if tripped), grows capacity via Allocate(m_nAlloc ? m_nAlloc * 2 : 16) when full, writes nullptr into m_pData[m_nNum], and increments m_nNum. After the loop it zeroes m_nField0C. Modders extending the pre-populated slot count from 6 can update the loop bound while respecting the initial capacity of 16.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) int32_t __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, uint32_t uType);

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
    const char* CStr();
};

void FormatString(CExoString* pOut, const char* szFmt, const char* szFile, int32_t nLine);

template <class T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nAlloc;
    T* m_pData;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    ~CExoArrayList();

    void Allocate(int32_t nSize);

    __forceinline void Add(T item) {
        if (m_nNum > m_nAlloc) {
            CExoString sMsg;
            FormatString(&sMsg, "%s:%d", "ExoArrayList.h", 0x77c);
            MessageBoxA(0, sMsg.CStr(), "Error", 0x1010);
        }
        if (m_nNum == m_nAlloc) {
            int32_t nNewAlloc = (m_nAlloc != 0) ? (m_nAlloc * 2) : 16;
            Allocate(nNewAlloc);
        }
        m_pData[m_nNum] = item;
        m_nNum++;
    }
};

struct CClass653380 {
    CExoString m_sName;
    int32_t m_nField0C;
    int32_t m_nField10;
    CExoArrayList<void*> m_arrItems;

    CClass653380();
};

CClass653380::CClass653380() {
    m_nField10 = 1;
    for (int32_t i = 0; i < 6; ++i) {
        m_arrItems.Add(0);
    }
    m_nField0C = 0;
}
