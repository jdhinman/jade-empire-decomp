// Function: je_crt_0056ed10
// Address:  0x0056ed10 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:50.671Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ed10
/*
 * Notes:
 * SetTexture updates the icon widget embedded at offset +0x298 on this panel. The method receives a 12-byte GUI string by value and destroys that argument before returning with ret 0xc. It constructs a 16-byte resource reference from the string and calls SetTextureResRef with force flag 0. Modeling the resource reference as four dwords avoids a stack security cookie. Modders replacing this panel texture should keep the +0x298 widget offset and pass a resource name that the resource-reference constructor can parse.
 */

struct GuiString {
    char* data;
    unsigned int length;
    unsigned int capacity;
    ~GuiString();
};
struct ResRef16 {
    unsigned int w0, w1, w2, w3;
    ResRef16(const GuiString& str);
};
struct GuiIconWidget {
    char pad[0xc4];
    void SetTextureResRef(const ResRef16& resRef, int flag);
};
struct Obj0056ed10 {
    char m_pad[0x298];
    GuiIconWidget m_icon;
    void SetTexture(GuiString name);
};
void Obj0056ed10::SetTexture(GuiString name) {
    ResRef16 res(name);
    m_icon.SetTextureResRef(res, 0);
}
