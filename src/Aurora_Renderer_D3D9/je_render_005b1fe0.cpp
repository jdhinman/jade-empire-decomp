// Function: je_render_005b1fe0
// Address:  0x005b1fe0 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:22:59.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1fe0
/*
 * Notes:
 * Destructor for a derived renderer mesh/geometry object inheriting from a 0x120-byte base class (CBase, with a handle/pointer at +0x00) and embedding four CExoArrayList containers (+0x120 with 0x34-byte non-trivial elements, +0x13c, +0x148, and +0x154) plus a heap buffer pointer at +0x134. In its body (EH state 4), it invokes Cleanup() if m_p00 is non-null, resets m_p00 and frees m_p134, and shrinks m_arr148 and m_arr13C to zero via inline SetSize(0). The compiler then unwinds all four array lists in reverse order (EH states 3..0, using eh_vector_destructor_iterator with stride 0x34 for +0x120) before calling ~CBase().
 */

typedef int int32_t;

struct CElem34 {
    char m_pad[0x34];
    ~CElem34();
};

template <class T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CBase {
    void* m_p00;
    char m_pad4[0x120 - 4];

    ~CBase();
};

struct CDerived : public CBase {
    CExoArrayList<CElem34> m_arr120;
    char m_pad12C[0x134 - 0x12c];
    char* m_p134;
    int32_t m_n138;
    CExoArrayList<int32_t> m_arr13C;
    CExoArrayList<void*> m_arr148;
    CExoArrayList<int32_t> m_arr154;

    void Cleanup();
    ~CDerived();
};

CDerived::~CDerived() {
    if (m_p00 != 0) {
        Cleanup();
    }
    m_p00 = 0;
    if (m_p134 != 0) {
        delete[] m_p134;
        m_p134 = 0;
    }
    m_arr148.SetSize(0);
    m_arr13C.SetSize(0);
}
