// Function: je_crt_0051a120
// Address:  0x0051a120 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:08.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a120
/*
 * Notes:
 * Function je_crt_0051a120 (sub_0051a120) is a __thiscall member function taking three stack arguments (ret 0xc): TargetObject* pObj ([esp+0x28]), void* pArg2 ([esp+0x2c]), and void* pArg3 ([esp+0x30] / [esp+0x38] after two pushes). It constructs a 16-byte RAII local object (ResourceBuffer, local frame 0x10 at [esp+0x8]) via je_crt_00653480 and destroys it on scope exit via je_render_005a1a50, which automatically emits the standard MSVC 2003 /EHsc fs:0x0 SEH frame with try-level transitions -1 -> 0 -> -1. If pObj is non-null, it invokes virtual slot 49 (vtable offset +0xc4) returning a bool and promotes the ternary result into a 32-bit int (producing movzx eax, al on the non-null path and xor eax, eax on the null path). It then reads the loader pointer from global g_pResourceSystem at offset +0x10, writes the low byte of the flag into loader offset +0x0c, and calls je_res_0065a180(pArg3, &buf, 0, 1) on the same loader instance. Finally, it forwards (pObj, pArg2, &buf) to this->ProcessLoaded (je_crt_00519f20), saves the 32-bit return value in esi across the ResourceBuffer destructor call, restores fs:0x0, and returns the saved result. Edge cases: passing a null pObj safely skips the virtual call and clears loader+0x0c to 0; exceptions thrown by any callee unwind ResourceBuffer cleanly via the /EHsc frame.
 */

#include "je_common.h"

struct ResourceBuffer {
    uint32_t m_data[4];
    ResourceBuffer();
    ~ResourceBuffer();
};

struct TargetObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual bool v49();
};

struct ResourceLoader {
    uint32_t m_pad[3];
    uint8_t m_bFlag;
    void LoadResource(void* pDesc, ResourceBuffer* pBuf, int nFlag0, int nFlag1);
};

struct ResourceSystem {
    uint32_t m_pad[4];
    ResourceLoader* m_pLoader;
};

extern ResourceSystem* g_pResourceSystem;

struct CResourceHelper {
    int ProcessLoaded(TargetObject* pObj, void* pArg2, ResourceBuffer* pBuf);
    int sub_0051a120(TargetObject* pObj, void* pArg2, void* pArg3);
};

int CResourceHelper::sub_0051a120(TargetObject* pObj, void* pArg2, void* pArg3) {
    ResourceBuffer buf;
    int flag = pObj ? pObj->v49() : 0;
    ResourceLoader* pLoader = g_pResourceSystem->m_pLoader;
    pLoader->m_bFlag = (uint8_t)flag;
    pLoader->LoadResource(pArg3, &buf, 0, 1);
    return this->ProcessLoaded(pObj, pArg2, &buf);
}
