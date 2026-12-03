// Function: je_res_0069b370
// Address:  0x0069b370 (1148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:55.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b370
/*
 * Notes:
 * Resource_Scripting.cpp non-virtual __thiscall destructor (VA 0x0069B370, 1148 bytes, 0 stack args) for a 236-byte (0xEC) scripting resource/table container object. Under MSVC .NET 2003 /EHsc, the function installs an SEH frame initialized to unwind state 2 for its three non-trivial member subobjects and tears down all heap-owned arrays before unwinding those members in reverse declaration order. Struct layout and teardown order: +0x00..+0x1B are untouched header fields; +0x1C is an array of 12-byte objects destroyed via __ehvec_dtor (stride 0xC) and operator delete[]. When count +0x20 > 0, it frees 12-byte object array +0x24, POD array +0x28, and two jagged pointer arrays (+0x2C, +0x30) of length m_n20 (nulling each element pointer after delete[] before freeing the outer pointer array), then clears +0x20 to 0. When count +0x34 > 0, it frees +0x38 (12-byte array), POD arrays +0x3C and +0x40, 12-byte array +0x48 (notably freed before POD array +0x44), POD array +0x44, and jagged array +0x4C, then clears +0x34 to 0. It then null-checks and frees POD arrays (+0x54..+0x5C, +0x6C..+0x78, +0x80..+0x8C) and 12-byte object arrays (+0x60..+0x64, +0x90..+0x9C), skipping untouched fields at +0x50, +0x68, and +0x7C. Finally, EH unwind transitions 2->1->0->-1 destroy two distinct 32-byte CResHelper-style template resource handles at +0xCC and +0xA0 (inlined virtual destructors resetting their own vtables, cancelling demanded requests at +0x04/+0x08, releasing via g_pResManager, and virtually deleting the resource if uncached) with an out-of-line 12-byte member destructor called at +0xC0 in between. Using distinct template instantiations for +0xA0 and +0xCC prevents MSVC from hoisting a shared vtable address into edi, reproducing exact immediate vtable stores; zero/negative counts safely bypass the counted loops and explicit null guards protect all pointer deallocations.
 */

#include "je_common.h"

struct ScriptString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ~ScriptString();
};

struct ResObject {
    virtual ~ResObject();
    void CancelRequest();
};

struct ResManager {
    int32_t ReleaseResObject(ResObject *res);
};

extern ResManager *g_pResManager;

template <int Tag>
struct ResHandle {
    int32_t m_bDemanded;
    ResObject *m_pRes;
    uint32_t m_pad0c[5];

    virtual ~ResHandle() {
        if (m_pRes != 0) {
            if (m_bDemanded != 0) {
                m_pRes->CancelRequest();
                m_bDemanded = 0;
            }
            if (!g_pResManager->ReleaseResObject(m_pRes)) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
};

struct sub_0069b370 {
    uint32_t m_pad00[7];
    ScriptString *m_p1c;
    int32_t m_n20;
    ScriptString *m_p24;
    int32_t *m_p28;
    ScriptString **m_pp2c;
    ScriptString **m_pp30;
    int32_t m_n34;
    ScriptString *m_p38;
    int32_t *m_p3c;
    int32_t *m_p40;
    int32_t *m_p44;
    ScriptString *m_p48;
    ScriptString **m_pp4c;
    int32_t m_n50;
    int32_t *m_p54;
    int32_t *m_p58;
    int32_t *m_p5c;
    ScriptString *m_p60;
    ScriptString *m_p64;
    int32_t m_n68;
    int32_t *m_p6c;
    int32_t *m_p70;
    int32_t *m_p74;
    int32_t *m_p78;
    int32_t m_n7c;
    int32_t *m_p80;
    int32_t *m_p84;
    int32_t *m_p88;
    int32_t *m_p8c;
    ScriptString *m_p90;
    ScriptString *m_p94;
    ScriptString *m_p98;
    ScriptString *m_p9c;
    ResHandle<1> m_resA0;
    ScriptString m_strC0;
    ResHandle<2> m_resCC;

    ~sub_0069b370();
};

sub_0069b370::~sub_0069b370() {
    if (m_p1c != 0) {
        delete[] m_p1c;
    }
    if (m_n20 > 0) {
        if (m_p24 != 0) {
            delete[] m_p24;
        }
        if (m_p28 != 0) {
            delete[] m_p28;
        }
        if (m_pp2c != 0) {
            for (int32_t i = 0; i < m_n20; i++) {
                if (m_pp2c[i] != 0) {
                    delete[] m_pp2c[i];
                    m_pp2c[i] = 0;
                }
            }
            delete[] m_pp2c;
        }
        if (m_pp30 != 0) {
            for (int32_t i = 0; i < m_n20; i++) {
                if (m_pp30[i] != 0) {
                    delete[] m_pp30[i];
                    m_pp30[i] = 0;
                }
            }
            delete[] m_pp30;
        }
        m_n20 = 0;
    }
    if (m_n34 > 0) {
        if (m_p38 != 0) {
            delete[] m_p38;
        }
        if (m_p3c != 0) {
            delete[] m_p3c;
        }
        if (m_p40 != 0) {
            delete[] m_p40;
        }
        if (m_p48 != 0) {
            delete[] m_p48;
        }
        if (m_p44 != 0) {
            delete[] m_p44;
        }
        if (m_pp4c != 0) {
            for (int32_t i = 0; i < m_n34; i++) {
                if (m_pp4c[i] != 0) {
                    delete[] m_pp4c[i];
                    m_pp4c[i] = 0;
                }
            }
            delete[] m_pp4c;
        }
        m_n34 = 0;
    }
    if (m_p54 != 0) {
        delete[] m_p54;
    }
    if (m_p58 != 0) {
        delete[] m_p58;
    }
    if (m_p5c != 0) {
        delete[] m_p5c;
    }
    if (m_p60 != 0) {
        delete[] m_p60;
    }
    if (m_p64 != 0) {
        delete[] m_p64;
    }
    if (m_p6c != 0) {
        delete[] m_p6c;
    }
    if (m_p70 != 0) {
        delete[] m_p70;
    }
    if (m_p74 != 0) {
        delete[] m_p74;
    }
    if (m_p78 != 0) {
        delete[] m_p78;
    }
    if (m_p80 != 0) {
        delete[] m_p80;
    }
    if (m_p84 != 0) {
        delete[] m_p84;
    }
    if (m_p88 != 0) {
        delete[] m_p88;
    }
    if (m_p8c != 0) {
        delete[] m_p8c;
    }
    if (m_p90 != 0) {
        delete[] m_p90;
    }
    if (m_p94 != 0) {
        delete[] m_p94;
    }
    if (m_p98 != 0) {
        delete[] m_p98;
    }
    if (m_p9c != 0) {
        delete[] m_p9c;
    }
}
