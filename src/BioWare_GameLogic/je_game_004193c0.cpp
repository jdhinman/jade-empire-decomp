// Function: je_game_004193c0
// Address:  0x004193c0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:15.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004193c0
/*
 * Notes:
 * This destructor empties an owning pointer list stored at offset +0x18. While the list head is non-null it pops the front node, deletes that node, and repeats until the list is empty. After the loop it runs the list destructor, which releases any remaining list bookkeeping. The function is thiscall with no stack arguments and uses an EH frame so a throwing delete still destroys the list member. Modders inserting nodes into this list must allocate them with the matching operator new path, because teardown always uses operator delete on the popped pointer and does not call a typed destructor first.
 */

struct NodeList {
    void* m_head;
    void* m_tail;
    int m_count;
    void* PopFront();
    ~NodeList();
};
struct Obj004193c0 {
    char m_pad[0x18];
    NodeList m_list;
    ~Obj004193c0();
};
Obj004193c0::~Obj004193c0() {
    while (m_list.m_head) {
        void* p = m_list.PopFront();
        operator delete(p);
    }
}
