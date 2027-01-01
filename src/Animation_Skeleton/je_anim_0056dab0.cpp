// Function: je_anim_0056dab0
// Address:  0x0056dab0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:18.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056dab0
/*
 * Notes:
 * SetTexture updates the icon widget embedded at offset +0x260. The method takes a 12-byte GUI string by value, so the callee destroys that string before returning with ret 0xc. It converts the string into a 16-byte resource reference on the stack and calls SetTextureResRef with force flag 0. The resource reference is modeled as four dwords rather than a character buffer so the compiler does not emit a security cookie. Modders swapping this icon should pass a valid resource name string and keep the +0x260 widget offset, because the same setter pattern is reused by neighboring UI panels.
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
struct Obj0056dab0 {
    char m_pad[0x260];
    GuiIconWidget m_icon;
    void SetTexture(GuiString name);
};
void Obj0056dab0::SetTexture(GuiString name) {
    ResRef16 res(name);
    m_icon.SetTextureResRef(res, 0);
}
