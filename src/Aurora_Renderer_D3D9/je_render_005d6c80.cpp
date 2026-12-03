// Function: je_render_005d6c80
// Address:  0x005d6c80 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:11:37.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6c80
/*
 * Notes:
 * LoadResFileByName is a cdecl resource-loading helper that validates a 16-character Aurora resource reference name before opening and reading it through a stack-allocated 0x20-byte CResHelper object. It first measures szName with an inlined strlen loop and returns 0 immediately if the string exceeds 16 characters (the maximum CResRef length). Otherwise, it implicitly constructs a 16-byte CResRef directly in the outgoing parameter slot via CResRef::CResRef(const char*) and constructs CResHelper(resRef, 0) under an EH guard (state 0), with a /GS security cookie protecting the stack frame because CResHelper contains an embedded 16-byte buffer. It then forwards the three trailing parameters (a2, a3, a4) to CResHelper::Load, saves the return value, steps the EH state back to -1, invokes CResHelper::~CResHelper, verifies the security cookie, and returns the load result. Modders replacing or intercepting asset loads by ResRef name should note the hard 16-character limit enforced before any resource manager lookup occurs.
 */

#include <string.h>

typedef unsigned int uint32_t;
typedef int int32_t;

class CResRef {
public:
    char m_resRef[16];
    CResRef(const char* szName);
};

class CResHelper {
public:
    char m_buf[16];
    uint32_t m_pad10[4];
    CResHelper(CResRef resRef, int32_t flags);
    ~CResHelper();
    int32_t Load(uint32_t a2, uint32_t a3, uint32_t a4);
};

int32_t LoadResFileByName(const char* szName, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (strlen(szName) > 16) {
        return 0;
    }
    CResHelper helper(szName, 0);
    return helper.Load(a2, a3, a4);
}
