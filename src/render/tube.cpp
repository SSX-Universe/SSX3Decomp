#include "render/tube.h"
#include "common.h"

INCLUDE_ASM("render/tube", __11cSimpleTubei);

#ifdef SKIP_ASM
cSimpleTube::cSimpleTube(int numSegments)
    : m_numSegments(numSegments), m_positions(0) {
    if (!m_initialized) {
        for (int i = 0; i < 262; i++) {
            m_vertices[i].a = 0xFF;
            m_vertices[i].r = m_R;
            m_vertices[i].g = m_G;
            m_vertices[i].b = m_B;
            m_vertices[i].one = 1.0f;
            m_vertices[i].pad = 0.0f;
            m_vertices[i].u = 0.0f;
            m_vertices[i].v = (i & 1) ? 1.0f : 0.0f;
        }
        m_initialized = 1;
    }
}
#endif

INCLUDE_ASM("render/tube", updateColours__11cSimpleTube);

#ifdef SKIP_ASM
void cSimpleTube::updateColours() {
    if (m_lastR != m_R || m_lastG != m_G || m_lastB != m_B) {
        for (int i = 0; i < 262; i++) {
            m_vertices[i].r = m_R;
            m_vertices[i].g = m_G;
            m_vertices[i].b = m_B;
        }
        m_lastR = m_R;
        m_lastG = m_G;
        m_lastB = m_B;
    }
}
#endif

INCLUDE_ASM("render/tube", _$_11cSimpleTube);

#ifdef SKIP_ASM
cSimpleTube::~cSimpleTube() {
    delete[] m_positions;
}
#endif
