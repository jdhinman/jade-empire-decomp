// Function: je_render_006475b0
// Address:  0x006475b0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:49:15.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006475b0
/*
 * Notes:
 * This helper lazily creates the global renderer tree used after render-target setup. If the global pointer is already non-null it returns immediately. Otherwise it allocates a 12-byte tree object and constructs it. The constructor calls the thiscall node allocator, stores the returned sentinel at +0x04, marks that node as nil with the byte at node offset +0x19, and points the sentinel left, parent, and right links at itself. The element count at +0x08 is cleared. If allocation fails, the global is stored as null. The function is cdecl, takes no arguments, and returns with a plain ret. The SEH frame exists because the tree constructor can throw; a failed constructor releases the allocation. Mods that reset renderer state must clear this global or the next call will keep the old tree. The sentinel layout matches the MSVC 7.1 map node used by the nearby tree insert and erase routines.
 */

struct TreeNode475 {
    TreeNode475* m_pLeft;
    TreeNode475* m_pParent;
    TreeNode475* m_pRight;
    char m_pad[0x18 - 0x0c];
    char m_nColor;
    char m_bNil;
};
struct Tree475b0 {
    int m_nCmp;
    TreeNode475* m_pHead;
    int m_nSize;
    TreeNode475* Buynode();
    Tree475b0();
};
Tree475b0::Tree475b0() {
    m_pHead = Buynode();
    m_pHead->m_bNil = 1;
    m_pHead->m_pParent = m_pHead;
    m_pHead->m_pLeft = m_pHead;
    m_pHead->m_pRight = m_pHead;
    m_nSize = 0;
}
Tree475b0* g_pTree475b0;
void __cdecl sub_006475b0() {
    if (g_pTree475b0 == 0) {
        g_pTree475b0 = new Tree475b0;
    }
}
