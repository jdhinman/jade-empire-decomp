// Function: je_res_00659c00
// Address:  0x00659c00 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:50:35.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659c00
/*
 * Notes:
 * Constructor for a Resource_Scripting object derived from CExoFile. ABI is thiscall with one filename argument and ret 4; the constructor returns this in EAX. It forwards the filename to the CExoFile constructor je_res_0065bbd0 together with resource type 0x7E2 (2018), a global resource-manager pointer, and two zero flags. After the 0x1C-byte base is built, eight dwords from +0x1C through +0x38 are cleared and +0x3C receives the result of Query (je_res_0065b6e0), which is likely a size, handle, or status read from the opened file. EH state 0 covers the constructed base while the derived fields are initialized. The caller is je_res_0065ac30. Modders changing the resource type must keep 0x7E2 if this object is expected to load that Aurora resource class. The eight cleared dwords are derived state and must stay between the CExoFile tail and the +0x3C result; inserting a field shifts Query's store. A failed file open still constructs the object, so callers must check Query's result rather than assuming the handle is valid. The filename argument is passed through unchanged to CExoFile.
 */

extern void* g_pRes659c00;
extern "C" void* memset(void* dst, int val, unsigned int n);
class CResBase659c00 {
public:
    CResBase659c00(void* p, int nType, void* pRes, int a, int b);
    ~CResBase659c00();
    unsigned char m_pad[0x1c];
    int Query();
};
class CResObj659c00 : public CResBase659c00 {
public:
    int m_a1c;
    int m_a20;
    int m_a24;
    int m_a28;
    int m_a2c;
    int m_a30;
    int m_a34;
    int m_a38;
    int m_n3c;
    CResObj659c00(void* p);
};
CResObj659c00::CResObj659c00(void* p)
    : CResBase659c00(p, 0x7e2, g_pRes659c00, 0, 0) {
    memset(&m_a1c, 0, 32);
    m_n3c = Query();
}
