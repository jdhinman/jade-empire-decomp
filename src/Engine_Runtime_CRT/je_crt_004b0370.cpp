// Function: je_crt_004b0370
// Address:  0x004b0370 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:52.076Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b0370
/*
 * Notes:
 * Default constructor of a polymorphic engine object. It runs the 0xA0-byte base constructor, writes the derived vtable, constructs the unwindable mid member at +0xA0 (size 0x78), then default-constructs two 16-byte CResRef members at +0x118 and +0x128. SEH state becomes 0 after the base and 1 after the mid member so a throw in either CResRef constructor destroys the mid member and the base. CResRef itself has a trivial destructor, so those two constructions do not bump the EH state. The constructor returns this in EAX. Modders adding fields must keep the mid member at +0xA0 and the resrefs at +0x118/+0x128; shifting them breaks every reader of those resource names. The empty body means all initialization lives in the member constructors.
 */

#include "je_common.h"
class C4b0370Base {
public:
    C4b0370Base();
    virtual ~C4b0370Base();
    unsigned char m_base[0x9c];
};
class C4b0370Mid {
public:
    C4b0370Mid();
    ~C4b0370Mid();
    unsigned char m_data[0x78];
};
class CResRef4b {
public:
    CResRef4b();
    unsigned char m_data[16];
};
class C4b0370 : public C4b0370Base {
public:
    C4b0370Mid m_mid;
    CResRef4b m_resA;
    CResRef4b m_resB;
    C4b0370();
};
C4b0370::C4b0370() {
}
