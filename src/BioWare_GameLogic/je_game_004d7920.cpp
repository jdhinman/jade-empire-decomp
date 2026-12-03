// Function: je_game_004d7920
// Address:  0x004d7920 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:30.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7920
/*
 * Notes:
 * Purpose: CResHelper::sub_004d7920 resolves, lazily constructs, and activates a Jade Empire BioWare Aurora/Odyssey resource of type 0x0BBF (decimal 3007) through the global resource manager g_pExoResMan. Struct layout & offsets: On CResHelper (this in ECX), offset 0x0C holds m_cResRef (16-byte CResRef) and offset 0x1C holds m_pRes (CResSpecific*). The allocated resource object CResSpecific derives from CResGFF with total size 0xB8 (184 bytes): vftable pointer at +0x00 (slot 0 destructor at +0x00, slot 1 virtual method at +0x04) and a 4-byte char file-type header tag m_cFileType at offset +0x8D. Behavior: First calls g_pExoResMan->Get(m_cResRef, 0xBBF) (je_res_006559c0) and caches the result in m_pRes. On cache miss, allocates 0xB8 bytes (je_crt_006b27aa), constructs the CResGFF base (je_res_00650120) and installs the derived vftable, copies the 4-byte type signature into offset +0x8D via strncpy (je_crt_006b2db0), and registers the object with g_pExoResMan->SetResObject(m_cResRef, 0xBBF, m_pRes) (je_res_00655a10). Finally invokes the virtual method at [vftable+0x04] on m_pRes. ABI & codegen rationale: Standard __thiscall with 0 stack args. Under MSVC 2003 /EHsc, calling the non-throwing-unspecified out-of-line base constructor CResGFF::CResGFF() inside operator new generates the exact fs:0 SEH unwind frame (state 0 during construction, reset to -1 right before strncpy) and shrink-wraps EBX inside the miss branch. Edge cases: No null check guards the strncpy call if operator new returns NULL (dereferencing address 0x8D), and g_pExoResMan must be non-null before invocation.
 */

#include "je_common.h"
#include <string.h>

class CResGFF {
public:
    CResGFF();
    virtual ~CResGFF();
    virtual int32_t OnResourceServiced();
    uint8_t m_pad0[0x89];
    char m_cFileType[4];
    uint8_t m_pad1[0x27];
};

class CResSpecific : public CResGFF {
public:
    CResSpecific() {}
    virtual int32_t OnResourceServiced();
};

class CExoResMan {
public:
    CResSpecific* Get(const CResRef& resRef, uint16_t resType);
    void SetResObject(const CResRef& resRef, uint16_t resType, CResGFF* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    uint8_t m_pad0[0x0c];
    CResRef m_cResRef;
    CResSpecific* m_pRes;

    void sub_004d7920();
};

void CResHelper::sub_004d7920() {
    m_pRes = g_pExoResMan->Get(m_cResRef, 0xbbf);
    if (!m_pRes) {
        m_pRes = new CResSpecific();
        strncpy(m_pRes->m_cFileType, "GFF ", 4);
        g_pExoResMan->SetResObject(m_cResRef, 0xbbf, m_pRes);
    }
    m_pRes->OnResourceServiced();
}
