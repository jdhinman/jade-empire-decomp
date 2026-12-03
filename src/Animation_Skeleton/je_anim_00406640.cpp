// Function: je_anim_00406640
// Address:  0x00406640 (568 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:28:12.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00406640
/*
 * Notes:
 * InitGlobal2DATables (VA 0x00406640, Animation_Skeleton.cpp) lazily initializes a global CExoArrayList of three C2DA table pointers (0x84 bytes per C2DA instance) used by the animation subsystem.
 * 
 * Lazy guard: checks g_a2DAs.num <= 0 and returns immediately if already populated. Otherwise calls g_a2DAs.Allocate(3) and sets g_a2DAs.num = 3.
 * 
 * Table construction and loading: for slots 0, 1, and 2 in sequence, heap-allocates a 0x84-byte C2DA instance under SEH protection (states 0, 1, and 2), constructs it with an implicit by-value CResRef from its table resource name and flag 0, stores the pointer into g_a2DAs[i], and immediately invokes Load2DArray().
 * 
 * Bounds-checked indexing: every g_a2DAs[i] access inlines CExoArrayList::operator[], which verifies num > i and logs an assertion failure at line 0x72b through g_pErrorSystem->m_pLogger before returning element[i]. Modders adding custom entries to these three animation 2DA tables can override the corresponding .2da resources directly.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* szName);
};

class C2DA {
public:
    uint8_t m_data[0x84];

    C2DA(CResRef resRef, int32_t bFlag);
    void Load2DArray();
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

extern CErrorSystem* g_pErrorSystem;

class CExoArrayList2DA {
public:
    C2DA** element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t nSize);
    C2DA*& operator[](int32_t nIndex) {
        if (num <= nIndex) {
            g_pErrorSystem->m_pLogger->Log(0x72b, "ExoArrayList.h", 0);
        }
        return element[nIndex];
    }
};

extern CExoArrayList2DA g_a2DAs;

void __cdecl InitGlobal2DATables() {
    if (g_a2DAs.num <= 0) {
        g_a2DAs.Allocate(3);
        g_a2DAs.num = 3;

        g_a2DAs[0] = new C2DA("table0", 0);
        g_a2DAs[0]->Load2DArray();

        g_a2DAs[1] = new C2DA("table1", 0);
        g_a2DAs[1]->Load2DArray();

        g_a2DAs[2] = new C2DA("table2", 0);
        g_a2DAs[2]->Load2DArray();
    }
}
