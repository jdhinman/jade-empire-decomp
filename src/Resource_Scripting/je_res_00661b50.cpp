// Function: je_res_00661b50
// Address:  0x00661b50 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:49.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661b50
/*
 * Notes:
 * This destructor tears down a compiled-resource holder. It first installs the derived vtable and calls Close to release loaded script or resource data. It then destroys the CExoString at +0x28, writes the base vtable, and destroys the base name string at +0x04. The base string begins at +0x04 because the vtable occupies +0x00. EH states step from 1 to 0 to -1 as the two strings are destroyed. Modders adding fields must preserve those two string offsets and the Close call, otherwise resource handles can leak or the unwind path will destroy the wrong member.
 */

class CExoStringMember {
public:
    ~CExoStringMember();
    unsigned char m_data[12];
};
class CResHolderBaseB50 {
public:
    CExoStringMember m_sName;
    virtual ~CResHolderBaseB50() {}
};
class CResHolderB50 : public CResHolderBaseB50 {
public:
    unsigned char m_pad0c[0x28 - 0x10];
    CExoStringMember m_sPath;
    void Close();
    virtual ~CResHolderB50();
};
CResHolderB50::~CResHolderB50() {
    Close();
}
