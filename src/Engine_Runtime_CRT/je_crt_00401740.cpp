// Function: je_crt_00401740
// Address:  0x00401740 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:44.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401740
/*
 * Notes:
 * Destructor for CScriptAction, the NWScript action closure object used by the Aurora virtual machine. je_crt_004a0020 documents that leftover actions are destroyed through this routine and then operator delete. Layout: +0x00 is an owned body pointer whose destructor is je_crt_00695190 and which is then released with operator delete; +0x10 is a raw heap pointer freed with operator delete and no null check; +0x18 is an embedded string/buffer destroyed by je_render_005a1a50. The body pointer is null-checked, cleared after the extra pointer has been loaded, and the extra slot is cleared after its free. EH state 0 covers the explicit frees; state -1 destroys the string member. The type is non-polymorphic. Callers include je_ai_00401c00, je_crt_0049d1c0, je_crt_004a0020, je_res_00697a40, and je_res_00697a60. Modders must keep the body destructor non-virtual because the listing uses a direct call. The extra pointer at +0x10 is always passed to operator delete, so it must be either a valid heap block or null; a dangling non-null value would crash. Clearing both slots prevents double-free if an owning queue destroys the action twice.
 */

void __cdecl operator delete(void*);
class CActionBody401740 {
public:
    ~CActionBody401740();
};
class CStr401740 {
public:
    ~CStr401740();
};
class CScriptAction401740 {
public:
    CActionBody401740* m_pBody;
    unsigned char m_pad04[0x0c];
    void* m_pExtra;
    unsigned char m_pad14[4];
    CStr401740 m_str;
    ~CScriptAction401740();
};
CScriptAction401740::~CScriptAction401740() {
    if (m_pBody != 0) {
        delete m_pBody;
    }
    void* pExtra = m_pExtra;
    m_pBody = 0;
    operator delete(pExtra);
    m_pExtra = 0;
}
