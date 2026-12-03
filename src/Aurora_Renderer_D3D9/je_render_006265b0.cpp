// Function: je_render_006265b0
// Address:  0x006265b0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:18:52.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006265b0
/*
 * Notes:
 * CListHelper::IncSize is the standard library std::list<T>::_Incsize helper instantiated for a 4-byte element type (max_size = 0x3fffffff). It installs an EH frame, reads the current list size from offset +0x08 (m_nSize), and checks whether 0x3fffffff - m_nSize < nCount. If adding nCount would overflow the maximum supported element count, it constructs a 16-character std::string containing "list<T> too long", constructs a std::length_error exception object on the stack under EH state 0, and throws it via _CxxThrowException. Otherwise, it adds nCount to m_nSize and returns. Modders inspecting renderer containers in memory can identify this function as standard STL list bookkeeping rather than custom game logic.
 */

#include <stdexcept>

typedef unsigned int uint32_t;

class CListHelper {
public:
    uint32_t m_pad00[2];
    uint32_t m_nSize;

    void IncSize(uint32_t nCount);
};

void CListHelper::IncSize(uint32_t nCount) {
    if (0x3fffffff - m_nSize < nCount) {
        throw std::length_error("list<T> too long");
    }
    m_nSize += nCount;
}
