#include "common.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/player.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/quadtree.h"

INCLUDE_ASM("_Unknown/func_002BB928", render__16cWorldPainterManP9cQuadTreePC13tQuadTreeNodeP9tBxVertexR8t4VectorT4);
#ifdef SKIP_ASM
void cWorldPainterMan::render(cQuadTree* tree, const tQuadTreeNode* node, tBxVertex* verts, t4Vector& lo, t4Vector& hi)
{
    if (node->isSubNode()) {
        t4Vector mid = (lo + hi) / 2.0f;
        t4Vector left(lo.x, mid.y, 0.0f, 1.0f);
        t4Vector right(hi.x, mid.y, 0.0f, 1.0f);
        t4Vector bottom(mid.x, lo.y, 0.0f, 1.0f);
        t4Vector top(mid.x, hi.y, 0.0f, 1.0f);
        render(tree, &tree->m_nodes[node->getSubNode(0)], verts, lo, mid);
        render(tree, &tree->m_nodes[node->getSubNode(1)], verts, left, top);
        render(tree, &tree->m_nodes[node->getSubNode(2)], verts, bottom, right);
        render(tree, &tree->m_nodes[node->getSubNode(3)], verts, mid, hi);
    } else {
        cGraphicsMan* graphics = D_004A5B80;
        t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->getPosition();
        verts[0].p = t4Vector(lo.x, lo.y, pos.z, 1.0f);
        verts[1].p = t4Vector(hi.x, lo.y, pos.z, 1.0f);
        verts[2].p = t4Vector(hi.x, hi.y, pos.z, 1.0f);
        verts[3].p = t4Vector(lo.x, hi.y, pos.z, 1.0f);
        verts[4].p = t4Vector(lo.x, lo.y, pos.z, 1.0f);
        graphics->RenderLineStrip(5, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
    }
}
#endif
