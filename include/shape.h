#ifndef SHAPE_H
#define SHAPE_H

// Stand-in for EA's shape (texture) library, until its real header is reconstructed.

struct SHAPE;

// The start of a shape file: a directory of the shapes in it. The member names are descriptive.
struct tShapeFileHeader {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ int NumShapes;
    /* 0x0C */ char Unknown0C[0x4];
    struct tEntry {
        /* 0x0 */ char Name[4];
        /* 0x4 */ int Offset; // from the start of the file
    };
    /* 0x10 */ tEntry Entries[1]; // NumShapes of them
};

// Inline in the PSP build.
inline int INLINESHAPE_count(const void* file)
{
    return static_cast<const tShapeFileHeader*>(file)->NumShapes;
}

inline void* INLINESHAPE_pointer(void* file, int index)
{
    return static_cast<char*>(file) + static_cast<tShapeFileHeader*>(file)->Entries[index].Offset;
}

#ifdef __cplusplus
extern "C" {
#endif

// Returns the shape unpacked: a new buffer if it was packed, otherwise the shape itself.
void* SHAPE_unpack(void* shape);

#ifdef __cplusplus
}
#endif

#endif /* SHAPE_H */
