#include "common.h"
#include "path/pathsys.h"
#include "bx/bxutil.h"
#include "vector.h"

INCLUDE_ASM("path/pathsys", func_0026A9B0);

INCLUDE_ASM("path/pathsys", func_0026AA80);

INCLUDE_ASM("path/pathsys", func_0026AB20);

INCLUDE_ASM("path/pathsys", func_0026AC48);

INCLUDE_ASM("path/pathsys", func_0026AC88);

INCLUDE_ASM("path/pathsys", func_0026AD00);

INCLUDE_ASM("path/pathsys", func_0026AD70);

INCLUDE_ASM("path/pathsys", func_0026ADA0__Fv);
#ifdef SKIP_ASM
void func_0026ADA0() {}
#endif

INCLUDE_ASM("path/pathsys", func_0026ADA8);

INCLUDE_ASM("path/pathsys", func_0026ADE8);

INCLUDE_ASM("path/pathsys", func_0026ADF0);

INCLUDE_ASM("path/pathsys", func_0026AE70);

INCLUDE_ASM("path/pathsys", purgePaths__8cPathSys);
#ifdef SKIP_ASM
// Frees the path arrays, and the path file if this system loaded it.
void cPathSys::purgePaths()
{
    delete[] AIPaths;
    AIPaths = 0;
    delete[] TrackPaths;
    TrackPaths = 0;
    if (Data != 0 && m_bIsFileLoaded) {
        delete[] Data;
    }
    Data = 0;
    m_bIsFileLoaded = false;
}
#endif

INCLUDE_ASM("path/pathsys", func_0026AF70);

INCLUDE_ASM("path/pathsys", func_0026AF88);

INCLUDE_ASM("path/pathsys", func_0026AF98);

INCLUDE_ASM("path/pathsys", func_0026AFB8);

INCLUDE_ASM("path/pathsys", func_0026B178);

INCLUDE_ASM("path/pathsys", cPathSys_resolvePaths);

INCLUDE_ASM("path/pathsys", func_0026B410);

INCLUDE_ASM("path/pathsys", func_0026B508);

INCLUDE_ASM("path/pathsys", func_0026B550);

INCLUDE_ASM("path/pathsys", isStartpoint__C8cPathSys14tPathStartTypei);
#ifdef SKIP_ASM
bool cPathSys::isStartpoint(tPathStartType type, int arg) const
{
    for (int i = 0; i < NumStartpoints; i++)
    {
        if (Startpoints[i].Type == type && Startpoints[i].Arg == arg)
        {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("path/pathsys", getStartpoint__C8cPathSys14tPathStartTypei);
#ifdef SKIP_ASM
// Falls back to the first start point when there's no exact one.
tPathStartpoint* cPathSys::getStartpoint(tPathStartType type, int arg) const
{
    for (int i = 0; i < NumStartpoints; i++)
    {
        if (Startpoints[i].Type == type && Startpoints[i].Arg == arg)
        {
            return &Startpoints[i];
        }
    }
    if (NumStartpoints > 0)
    {
        return Startpoints;
    }
    return 0;
}
#endif

INCLUDE_ASM("path/pathsys", func_0026B648);

INCLUDE_ASM("path/pathsys", func_0026B680);

INCLUDE_ASM("path/pathsys", func_0026B7D8);

INCLUDE_ASM("path/pathsys", loadStartpoints__8cPathSysPc);

INCLUDE_RODATA("path/pathsys", D_00481438);

INCLUDE_RODATA("path/pathsys", D_00481448);

INCLUDE_RODATA("path/pathsys", D_00481478);

INCLUDE_ASM("path/pathsys", pathREAD_t3Vector__FP8t3VectorPCc);
#ifdef SKIP_ASM
void pathREAD_t3Vector(t3Vector* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(t3Vector));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_tInt32__FPiPCc);
#ifdef SKIP_ASM
void pathREAD_tInt32(int* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(int));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_float__FPfPCc);
#ifdef SKIP_ASM
void pathREAD_float(float* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(float));
    }
}
#endif

