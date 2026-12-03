// Function: je_crt_00478fe0
// Address:  0x00478fe0 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:32:19.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478fe0
/*
 * Notes:
 * Destructor for the 0x34-byte engine script/event payload object (CScriptEvent / CEvent34, paired with constructor 0x00478F90). The event stores four Variant-A CExoArrayList arrays after its 4-byte header (+0x00): integer parameters at +0x04, float parameters at +0x10, 12-byte CExoString parameters at +0x1C, and object ID parameters at +0x28. The destructor body explicitly frees and zeroes all four arrays (in order: ints, floats, objects, strings) before the compiler-generated reverse-order member destructors unwind states 3 down to -1. Modders inspecting or constructing custom NWScript events in memory can rely on this exact 0x34-byte layout.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    ~CExoString();
};

template <class T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    T* m_pData;

    void Clear() {
        if (m_pData != 0) {
            delete[] m_pData;
            m_pData = 0;
            m_nAlloc = 0;
        }
        m_nCount = 0;
    }

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CEvent34 {
    int32_t m_n00;
    CExoArrayList<int32_t> m_ints;
    CExoArrayList<float> m_floats;
    CExoArrayList<CExoString> m_strings;
    CExoArrayList<uint32_t> m_objects;

    ~CEvent34();
};

CEvent34::~CEvent34() {
    m_ints.Clear();
    m_floats.Clear();
    m_objects.Clear();
    m_strings.Clear();
}
