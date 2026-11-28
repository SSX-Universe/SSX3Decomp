#ifndef SHAPE_H
#define SHAPE_H

// Stand-in for EA's shape (texture) library, until its real header is reconstructed.

struct SHAPE;

// An EA shape (texture) file: its header, then a directory of the images in it. Names from SSX-Library's
// OldShapeHandler (MagicWord, FileSize, ImageCount, Format; ShapeImage's Shortname and Offset).
struct tShapeImage {
    /* 0x0 */ char Shortname[4];
    /* 0x4 */ int Offset; // from the start of the file
};

struct tShapeFile {
    /* 0x00 */ char MagicWord[4]; // "SHPS" on the PS2
    /* 0x04 */ int FileSize;
    /* 0x08 */ int ImageCount;
    /* 0x0C */ char Format[4];
    /* 0x10 */ tShapeImage ShapeImages[1]; // ImageCount of them
};

// Inline in the PSP build.
inline int INLINESHAPE_count(const void* file)
{
    return static_cast<const tShapeFile*>(file)->ImageCount;
}

inline void* INLINESHAPE_pointer(void* file, int index)
{
    return static_cast<char*>(file) + static_cast<tShapeFile*>(file)->ShapeImages[index].Offset;
}

#ifdef __cplusplus
extern "C" {
#endif

// Returns the shape unpacked: a new buffer if it was packed, otherwise the shape itself.
void* SHAPE_unpack(void* shape);
// Finds a shape in a loaded shape file by its name; 0 when it isn't there (unnamed; see docs/unnamed_symbols.md).
SHAPE* func_003B3900(void* file, const char* name);

#ifdef __cplusplus
}
#endif

#endif /* SHAPE_H */
