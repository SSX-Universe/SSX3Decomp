#ifndef WORLDPAINTER_WORLDPAINTERMAN_H
#define WORLDPAINTER_WORLDPAINTERMAN_H

#include "common.h"

class cBXString;
class cWorldPainterQuery;
class cWorldPainterLayer;
struct tWorldPainterRegionType;

// The head of a section's world painter data. Size 0x8.
struct tWPHeader {
    /* 0x0 */ int m_iVersion;
    /* 0x4 */ int m_iNumLayers;
};

// One section's world painter data. Size 0xC.
class cWorldPainterSection {
public:
    cWorldPainterSection();
    ~cWorldPainterSection();
    void unload();
    void update();
    void load(unsigned int uiSectionID, tWPHeader* pData); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md): starts loading the section's data from the file called name.
    void load(const cBXString& name); // descriptive name
    void resolve();
    cWorldPainterLayer** getWPLayers() { return reinterpret_cast<cWorldPainterLayer**>(m_pWPHeader + 1); }
    int getNumWPLayers() const { return m_pWPHeader->m_iNumLayers; }
    cWorldPainterLayer* getWPLayer(int iIndex) { return getWPLayers()[iIndex]; }
    // Whether the section's data is resolved and has any layers.
    bool hasLayerData() const { return m_iState == 3 && m_pWPHeader && getNumWPLayers() > 0; }

    /* 0x0 */ short m_iState;
    /* 0x2 */ short m_iStreamed;
    /* 0x4 */ int m_iAsyncHandle;
    /* 0x8 */ tWPHeader* m_pWPHeader;
};

class cQuadTree;
union tQuadTreeNode;

// Only the members used by decompiled code are declared.
class cWorldPainterMan {
public:
    cWorldPainterMan();
    ~cWorldPainterMan();
    void init(int iNumSections);
    void update();
    // Unnamed (see docs/unnamed_symbols.md): loads a section's data from the file called name.
    void loadSection(unsigned int section, const cBXString& name); // descriptive name
    void load(unsigned int uiSectionID, tWPHeader* pData);
    // PSP name (the same calls as the PSP render(void)): draws the world painter debug view (cWorldPainterManRender
    // calls it).
    void render();
    // Draws the outline of every leaf under node (PSP name; render calls it on each tree's root): branches
    // split the square from lo to hi into four, leaves are drawn as a line strip at the first player's height.
    void render(cQuadTree* tree, const tQuadTreeNode* node, struct tBxVertex* vertlist, t4Vector& mincorner, t4Vector& maxcorner);
    static void reset();
    cWorldPainterQuery* getQuery(const tWorldPainterRegionType& type);
    bool hasLayerData(unsigned int uiSectionID) const { return m_pCache[uiSectionID].hasLayerData(); }
    cWorldPainterSection* getWPSection(int iIndex) { return &m_pCache[iIndex]; }
    static unsigned int getCurrSection() { return m_iCurrSection; }

    static unsigned int m_iCurrSection;

    /* 0x0 */ unsigned int m_uiNumSections;
    /* 0x4 */ cWorldPainterSection* m_pCache;
};

#endif /* WORLDPAINTER_WORLDPAINTERMAN_H */
