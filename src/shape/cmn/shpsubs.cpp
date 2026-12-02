#include "common.h"
#include "shape.h"

// A 4-character image name stored at any alignment (retail copies it with swl/swr).
struct tShapeName {
    int Value;
} __attribute__((packed));

INCLUDE_ASM("shape/cmn/shpsubs", func_003B3CD8);
#ifdef SKIP_ASM
void* func_003B3CD8(void* file, unsigned int index)
{
    tShapeFile* shapeFile = static_cast<tShapeFile*>(file);
    if (index < static_cast<unsigned int>(shapeFile->ImageCount)) {
        return static_cast<char*>(file) + shapeFile->ShapeImages[index].Offset;
    }
    return 0;
}
#endif
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_name);
#ifdef SKIP_ASM
char* SHAPE_name(const void* file, int index, char* name)
{
    const tShapeFile* shapeFile = static_cast<const tShapeFile*>(file);
    int word = 0;
    if (static_cast<unsigned int>(index) < static_cast<unsigned int>(shapeFile->ImageCount)) {
        word = *reinterpret_cast<const int*>(shapeFile->ShapeImages[index].Shortname);
    }
    reinterpret_cast<tShapeName*>(name)->Value = word;
    return name;
}
#endif
INCLUDE_ASM("shape/cmn/shpsubs", func_003B3D40);
#ifdef SKIP_ASM
void* func_003B3D40(const SHAPE* shape)
{
    void* result = 0;
    const SHAPE* node = shape;
    if (node != 0) {
        unsigned short flags;
        if (static_cast<unsigned char>(node->Unknown00) == 0x69) {
            result = const_cast<SHAPE*>(node + 1);
            flags = node->height;
        } else {
            do {
                int next = node->Unknown00 >> 8;
                node = next != 0 ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(node) + next) : 0;
                if (node == 0) {
                    return result;
                }
            } while (static_cast<unsigned char>(node->Unknown00) != 0x69);
            result = const_cast<SHAPE*>(node + 1);
            flags = node->height;
        }
        if (!(flags & 0x10)) {
            result = 0;
        }
    }
    return result;
}
#endif
