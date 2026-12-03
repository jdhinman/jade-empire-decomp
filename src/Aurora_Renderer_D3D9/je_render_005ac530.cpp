// Function: je_render_005ac530
// Address:  0x005ac530 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:29:00.740Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac530
/*
 * Notes:
 * CRenderDerived::~CRenderDerived is a non-virtual destructor for a 0x5c-byte renderer object derived from the 0x40-byte CRenderBase. It installs an EH guard at state 3, checks whether the leading handle/pointer at offset +0x00 (m_val00) is non-null, calls Cleanup() if so, and unconditionally clears +0x00 to zero. It then unwinds three embedded dynamic array members in reverse order while stepping the EH state byte from 2 down to 0: two 8-byte arrays at +0x54 and +0x4c freed directly via delete[] (combining their stack cleanup into a single add esp, 8), and a 12-byte null-checked array at +0x40 freed via delete[] only when non-null. Finally, it resets the EH state to -1 and invokes CRenderBase::~CRenderBase. Modders inspecting or hooking renderer buffer teardown can use these offsets to access the three owned buffer pointers.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CRenderBase {
public:
    uint32_t m_val00;
    uint8_t m_pad04[0x3c];
    ~CRenderBase();
};

class CCheckedArray {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CCheckedArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CUncheckedArray {
public:
    void* m_pData;
    int32_t m_nNum;
    ~CUncheckedArray() {
        delete[] m_pData;
    }
};

class CRenderDerived : public CRenderBase {
public:
    CCheckedArray m_arr40;
    CUncheckedArray m_arr4C;
    CUncheckedArray m_arr54;

    void Cleanup();
    ~CRenderDerived();
};

CRenderDerived::~CRenderDerived() {
    if (m_val00 != 0) {
        Cleanup();
    }
    m_val00 = 0;
}
