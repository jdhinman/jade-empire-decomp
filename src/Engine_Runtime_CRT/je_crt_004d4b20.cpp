// Function: je_crt_004d4b20
// Address:  0x004d4b20 (504 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:08:45.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d4b20
/*
 * Notes:
 * Computes the planar boids/crowd separation steering force for a steering agent (CSteeringAgent, stride 0x74) relative to an array of nCount neighboring agents, returning the resulting 2D force vector (with z zeroed) by value via sret.
 * 
 * Class & Fields (CSteeringAgent):
 * - +0x00 m_vPosition: Vector world position of the agent.
 * - +0x18 m_vHeading: Vector current heading/velocity bias vector.
 * - Global g_fSeparationRadius (0x0075b464, default 2.0f): distance threshold within which neighbors exert repulsive force.
 * 
 * Algorithm & Edge Cases:
 * - Initializes accumulator vForce = (0,0,0) and iterates i = 0..nCount-1 over pNeighbors[i] (stride 0x74).
 * - Skips self/coincident neighbors using VectorsEqual(&vOtherPos, &m_vPosition) (0x005c2930).
 * - Computes offset vDiff = pNeighbors[i].GetPosition() - m_vPosition and planar distance fDist = VectorLength2D(&vDiff) (0x005c09a0).
 * - When fDist < g_fSeparationRadius:
 *   - Normalizes vDiff via NormalizeVector(&vDiff) (0x005c0b50).
 *   - Accumulates inverse-square repulsion (-vDiff) * (1.0f / (g_fSeparationRadius * g_fSeparationRadius)).
 *   - Accumulates heading-weighted proximity bias m_vHeading * (g_fSeparationRadius - fDist).
 * - Zeroes vForce.z = 0.0f before returning vForce.
 * 
 * Compiler Codegen Notes:
 * - Returning m_vPosition by value via GetPosition() into a temporary before subtraction allocates the exact 0x6C-byte stack frame, and multiplying (-vDiff) by (1.0f / (r * r)) matches the exact fmul/fdivr/fstp x87 sequence.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vector operator-() const {
        return Vector(-x, -y, -z);
    }

    Vector& operator+=(const Vector& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector operator*(const Vector& a, float s) {
    return Vector(a.x * s, a.y * s, a.z * s);
}

extern "C" {
    int VectorsEqual(const Vector* pA, const Vector* pB);
    float VectorLength2D(const Vector* pVec);
    Vector NormalizeVector(const Vector* pVec);
}

extern float g_fSeparationRadius;

class CSteeringAgent {
public:
    Vector m_vPosition;           // +0x00
    unsigned char m_pad0C[0x0C];
    Vector m_vHeading;            // +0x18
    unsigned char m_pad24[0x50];  // total size 0x74

    Vector GetPosition() const { return m_vPosition; }
    Vector ComputeSeparationForce(const CSteeringAgent* pNeighbors, int nCount);
};

Vector CSteeringAgent::ComputeSeparationForce(const CSteeringAgent* pNeighbors, int nCount) {
    Vector vForce;
    Vector vDiff;

    for (int i = 0; i < nCount; ++i) {
        Vector vOtherPos = pNeighbors[i].GetPosition();
        if (!VectorsEqual(&vOtherPos, &m_vPosition)) {
            Vector vOtherPos2 = pNeighbors[i].GetPosition();
            vDiff = vOtherPos2 - m_vPosition;
            float fDist = VectorLength2D(&vDiff);
            if (fDist < g_fSeparationRadius) {
                vDiff = NormalizeVector(&vDiff);
                vForce += (-vDiff) * (1.0f / (g_fSeparationRadius * g_fSeparationRadius));
                vForce += m_vHeading * (g_fSeparationRadius - fDist);
            }
        }
    }

    vForce.z = 0.0f;
    return vForce;
}
