// Function: je_crt_004e3500
// Address:  0x004e3500 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:27:07.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3500
/*
 * Notes:
 * CAudioDerived::CAudioDerived constructs a 0x160-byte audio-system object derived from the 0x30-byte CAudioBase class. After invoking CAudioBase::CAudioBase(), it sets its derived vtable pointer, installs an EH guard at state 0, inline-initializes a 12-byte list container at +0x38 (zeroing m_pData, m_nNum, and m_nAlloc), and constructs three consecutive 0x5c-byte audio subobjects at +0x44, +0xa0, and +0xfc while stepping the EH state byte from 1 to 3. In the constructor body, it zeroes scalar fields at +0x34, +0x30, and +0x158 and initializes the sentinel/index field at +0x15c to -1. Modders inspecting audio channel or stream controllers in memory can locate the three 0x5c-byte sub-channels and list container directly at these offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CAudioBase {
public:
    CAudioBase();
    virtual ~CAudioBase();
    uint8_t m_pad04[0x2c];
};

class CSimpleList {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CSimpleList() {
        m_pData = 0;
        m_nNum = 0;
        m_nAlloc = 0;
    }
    ~CSimpleList();
};

class CAudioSub5C {
public:
    uint8_t m_pad00[0x5c];
    CAudioSub5C();
    ~CAudioSub5C();
};

class CAudioDerived : public CAudioBase {
public:
    uint32_t m_f30;
    uint32_t m_f34;
    CSimpleList m_list38;
    CAudioSub5C m_sub44;
    CAudioSub5C m_subA0;
    CAudioSub5C m_subFC;
    uint32_t m_f158;
    int32_t m_f15C;

    CAudioDerived();
};

CAudioDerived::CAudioDerived() {
    m_f34 = 0;
    m_f30 = 0;
    m_f158 = 0;
    m_f15C = -1;
}
