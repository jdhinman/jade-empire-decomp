// Function: je_ui_0051bcf0
// Address:  0x0051bcf0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:58.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bcf0
/*
 * Notes:
 * UI method that lazily creates an owned helper object stored at this+0xcc. If the pointer is already non-null the function returns immediately and leaves the existing object alone. Otherwise it calls operator new for 4 bytes, and if allocation succeeds constructs the helper with argument 0 via 0x00459930. The resulting pointer, or null on allocation failure, is stored back to +0xcc. EH state 0 covers the constructor so a throw frees the new block. Caller 0x0051d5a0 is the surrounding UI path. The helper is 4 bytes because new is passed size 4; the constructor argument is the constant 0, matching the sibling enable path that constructs the same helper type with 1. Mods that pre-seed +0xcc must store either null or a fully constructed helper; a dangling pointer will skip allocation and later use will crash. The method does not destroy a previous helper.
 */

class Helper_0051bcf0 {
public:
    int m_n;
    Helper_0051bcf0(int n);
};
class Cls_0051bcf0 {
public:
    unsigned char pad[0xcc];
    Helper_0051bcf0* m_pHelper;
    void EnsureHelper();
};
void Cls_0051bcf0::EnsureHelper() {
    if (m_pHelper == 0) {
        m_pHelper = new Helper_0051bcf0(0);
    }
}
