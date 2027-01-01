// Function: je_crt_00478f90
// Address:  0x00478f90 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:37.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478f90
/*
 * Notes:
 * CEvent34 constructor, paired with the matched destructor at 0x00478fe0. The 0x34-byte NWScript event payload stores a header dword at +0x00 and four CExoArrayList arrays: ints at +0x04, floats at +0x10, CExoString elements at +0x1c, and object ids at +0x28. Each array is count, alloc, data pointer. Construction zeros those twelve dwords and leaves the header untouched. The array constructor also calls Reserve(0), which does not allocate when capacity is already sufficient, but that call is why the constructor still installs an SEH frame even though no call remains in the optimized listing. The destructor later Clear()s the arrays, so a freshly constructed event is a valid empty parameter block. Mods that add a fifth array must grow the object past 0x34 and update both constructor and destructor. Callers include AI and game-logic sites that build script events. Thiscall constructor, this in ECX, returns this in EAX.
 */

typedef int int32_t;
struct CExoString { int a,b,c; ~CExoString(); };
template <class T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    T* m_pData;
    void Allocate(int32_t n);
    void Reserve(int32_t nCap) {
        if (nCap > m_nAlloc) {
            Allocate(nCap);
        }
    }
    CExoArrayList() {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Reserve(0);
    }
    ~CExoArrayList();
};
struct CEvent34 {
    int32_t m_n00;
    CExoArrayList<int> m_ints;
    CExoArrayList<float> m_floats;
    CExoArrayList<CExoString> m_strings;
    CExoArrayList<unsigned> m_objects;
    CEvent34();
    ~CEvent34();
};
CEvent34::CEvent34() {}
