// Function: je_crt_0043c570
// Address:  0x0043c570 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:07:33.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043c570
/*
 * Notes:
 * Destructor for a game data/state container class owning one heap-allocated subobject and six embedded CExoArrayList dynamic arrays. First, if the owned pointer at offset +0x80 is non-null, it frees the subobject internal buffer at +0x8 via operator delete (je_crt_006b2306), frees the subobject itself, and clears +0x80 to null. It then unwinds six embedded array members in reverse declaration order (EH states 5 down to -1): three POD arrays at +0x140, +0x130, and +0x114 (each freeing its data buffer via operator delete), a dynamic array of 12-byte CExoString objects at +0x8c (invoking eh_vector_destructor_iterator je_crt_006b2816 using the 4-byte element count cookie at ptr-4 before freeing ptr-4), and two more POD arrays at +0x2c and +0x20. Modders inspecting or allocating instances of this structure must ensure the +0x8c array is allocated with C++ array new[] so the element-count header at ptr-4 is valid during teardown.
 */

typedef int int32_t;

struct CExoString {
    char m_pad[0xc];
    ~CExoString();
};

struct CSub80 {
    int32_t m_a;
    int32_t m_b;
    char* m_pData;

    ~CSub80() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CArrayPOD {
    char* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    ~CArrayPOD() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CArrayStr {
    CExoString* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    ~CArrayStr() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CObj {
    char m_pad0[0x20];
    CArrayPOD m_arr20;
    CArrayPOD m_arr2C;
    char m_pad38[0x80 - 0x38];
    CSub80* m_pSub80;
    char m_pad84[0x8c - 0x84];
    CArrayStr m_arr8C;
    char m_pad98[0x114 - 0x98];
    CArrayPOD m_arr114;
    char m_pad120[0x130 - 0x120];
    CArrayPOD m_arr130;
    char m_pad13C[0x140 - 0x13c];
    CArrayPOD m_arr140;

    ~CObj();
};

CObj::~CObj() {
    if (m_pSub80 != 0) {
        delete m_pSub80;
        m_pSub80 = 0;
    }
}
