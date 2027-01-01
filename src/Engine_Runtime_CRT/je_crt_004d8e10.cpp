// Function: je_crt_004d8e10
// Address:  0x004d8e10 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:14.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8e10
/*
 * Notes:
 * Game/AI helper that requests a resource named by the CResRef stored at this+0x1C. It asks the resref for a C string, constructs a stack CExoString, and calls the shared RequestResource helper with the caller-supplied descriptor and that name. The temporary string is destroyed before return. The method is thiscall with one stack argument and ret 4. Modders changing resource names on this object must update the resref at +0x1C; the request path always re-reads it. Empty resrefs still construct a string and enter RequestResource, which itself skips empty names. Callers are AI routines that pass a resource descriptor as the stack argument.
 */

#include "je_common.h"
class CExoString8e {
public:
    char* m_s;
    unsigned int m_n;
    int m_t;
    CExoString8e(const char* s);
    ~CExoString8e();
};
class CResRef8e {
public:
    const char* GetResRefStr();
};
class C4d8e10 {
public:
    unsigned char m_pad[0x1c];
    CResRef8e m_res;
    void RequestResource(void* pDesc, const CExoString8e& name);
    void Request(void* pDesc);
};
void C4d8e10::Request(void* pDesc) {
    CExoString8e name(m_res.GetResRefStr());
    RequestResource(pDesc, name);
}
