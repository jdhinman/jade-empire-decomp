// Function: je_game_004238c0
// Address:  0x004238c0 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:13.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004238c0
/*
 * Notes:
 * Copy constructor for the 20-byte action-target record passed by value into several AI and game-logic methods. Layout: a 12-byte CExoString at +0x00 and two 32-bit fields at +0x0C and +0x10. The constructor default-constructs the destination string, copies +0x0C from the source, assigns the string from the source string, then copies +0x10. The source is a const reference, so the function ends with ret 4. The EH frame exists because the destination string has a destructor and assignment can throw. Callers that pass this record by value rely on this copy constructor and on a matching destructor. Modders who grow the record must update every by-value call site, because those sites reserve exactly 0x14 bytes for the temporary. The constructor returns this in EAX.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

class ActionTarget {
public:
    CExoString m_sName;
    int m_nField0C;
    int m_nField10;
    ActionTarget(const ActionTarget& other);
    ~ActionTarget();
};

ActionTarget::ActionTarget(const ActionTarget& other) {
    m_nField0C = other.m_nField0C;
    m_sName = other.m_sName;
    m_nField10 = other.m_nField10;
}
