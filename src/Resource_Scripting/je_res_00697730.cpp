// Function: je_res_00697730
// Address:  0x00697730 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:36:52.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697730
/*
 * Notes:
 * This is the destructor for the Aurora NWScript virtual machine (CVirtualMachine::~CVirtualMachine), completely documenting its top-level memory layout. It loops over the 8 recursion script frames at m_aFrames10 (+0x10, 0x28 bytes each), deleting each frame saved CVMStack* (+0x00) and bytecode buffer m_pCode10 (+0x10), and resetting frame metadata (+0x04=0, +0x08=13, +0x0c=0, +0x14=0). Next it deletes the optional CVMDebug* debugger/profiler at +0x3e0 (which calls Clear() and frees its internal array at +0x08). Finally, compiler-generated member unwinding destroys m_cache3C4 (+0x3c4), m_stack190 (+0x190), and the 8-element m_aFrames10 array via eh_vector_destructor_iterator.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CVMStack {
    char m_pad[0x18];
    ~CVMStack();
};

struct CScriptFrame {
    CVMStack* m_pStack00;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    uint8_t* m_pCode10;
    int32_t m_nCodeSize14;
    char m_pad18[0x28 - 0x18];

    ~CScriptFrame();
};

struct CVMCache {
    char m_pad[0x1c];
    ~CVMCache();
};

struct CDebugList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    void* m_pData;

    ~CDebugList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CVMDebug {
    CDebugList m_list00;

    void Clear();
    ~CVMDebug() {
        Clear();
    }
};

struct CVirtualMachine {
    char m_pad0[0x10];
    CScriptFrame m_aFrames10[8];
    char m_pad150[0x190 - 0x150];
    CVMStack m_stack190;
    char m_pad1A8[0x3c4 - 0x1a8];
    CVMCache m_cache3C4;
    CVMDebug* m_pDebug3E0;

    ~CVirtualMachine();
};

CVirtualMachine::~CVirtualMachine() {
    for (int32_t i = 0; i < 8; ++i) {
        if (m_aFrames10[i].m_pStack00 != 0) {
            delete m_aFrames10[i].m_pStack00;
            m_aFrames10[i].m_pStack00 = 0;
        }
        if (m_aFrames10[i].m_pCode10 != 0) {
            delete[] m_aFrames10[i].m_pCode10;
            m_aFrames10[i].m_pCode10 = 0;
        }
        m_aFrames10[i].m_nField04 = 0;
        m_aFrames10[i].m_nField08 = 0xd;
        m_aFrames10[i].m_nField0C = 0;
        m_aFrames10[i].m_nCodeSize14 = 0;
    }
    if (m_pDebug3E0 != 0) {
        delete m_pDebug3E0;
        m_pDebug3E0 = 0;
    }
}
