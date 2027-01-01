// Function: je_crt_00426570
// Address:  0x00426570 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:55.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426570
/*
 * Notes:
 * AI/game helper that replaces the node pointer at +0x7f0, called from the large routine at 0x0042ba90. The method is __thiscall with a plain ret. If the current node is non-null it runs the non-virtual destructor and operator delete. It does not clear the slot between delete and the subsequent allocation; the store of the new pointer overwrites the stale value. A 0x1c-byte node is then allocated and constructed with this owner. If allocation fails, null is stored. The EH frame is active around the new-expression so a throwing constructor frees the block. Mods that make the node polymorphic would change delete into a virtual call and break the match. The node size 0x1c and the owner argument are part of the ABI of this replacement path.
 */

class Cls_00426570;
class Node_00426570 {
public:
    ~Node_00426570();
    Node_00426570(Cls_00426570* pOwner);
    unsigned char pad[0x1c];
};
class Cls_00426570 {
public:
    unsigned char pad[0x7f0];
    Node_00426570* m_pNode;
    void ResetNode();
};
void Cls_00426570::ResetNode() {
    if (m_pNode != 0) {
        delete m_pNode;
    }
    m_pNode = new Node_00426570(this);
}
