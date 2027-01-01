// Function: je_game_00543480
// Address:  0x00543480 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:50.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543480
/*
 * Notes:
 * Constructor for a BioWare game-logic / UI object derived from the 0xD4-byte widget built by je_crt_0051d150. ABI is thiscall with one parent pointer argument and ret 4; the constructor returns this in EAX. After the base constructor it writes the derived vtable, builds a 16-byte CResRef on the stack from a string literal through je_res_00656c00, and passes that reference to Bind (je_ui_0051b970). It then calls Setup with constant 0x18, this, and a second string literal (je_crt_0051d270), and finally Finish (je_crt_0051d390). The CResRef is modeled as four dwords rather than a char array so MSVC does not emit a /GS cookie; the local frame is 0x14 bytes. EH state 0 covers the base object while the stack reference is live. The caller is je_crt_005653b0. Modders changing the resource name or the 0x18 setup code must keep the CResRef lifetime around Bind; Setup does not consume the stack reference. Because CResRef is trivially destructible here, there is no je_render_005a1a50 call on the way out. The two string literals are part of the object's default resource identity.
 */

class CResRef543480 {
public:
    unsigned int m_a;
    unsigned int m_b;
    unsigned int m_c;
    unsigned int m_d;
    CResRef543480(const char* sz);
};
extern const char g_szName543480[];
extern const char g_szPath543480[];
class CGameBase543480 {
public:
    CGameBase543480(void* p);
    virtual ~CGameBase543480();
};
class CGameObj543480 : public CGameBase543480 {
public:
    void Bind(CResRef543480* pRef);
    void Setup(int n, CGameObj543480* p, const char* sz);
    void Finish();
    CGameObj543480(void* p);
};
CGameObj543480::CGameObj543480(void* p) : CGameBase543480(p) {
    CResRef543480 ref(g_szName543480);
    Bind(&ref);
    Setup(0x18, this, g_szPath543480);
    Finish();
}
