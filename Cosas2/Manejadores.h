#ifndef MANEJADORES_H
    #define MANEJADORES_H
    #include "../Win/DefGeneral.h"
    typedef void  *MANEJADOR;
    typedef void **MMANEJADOR;
    typedef struct {
        U32 RET_FUNCION;
        ADMIN_ERROR RET_GetLastError;
    } RET;
    typedef struct {
        int X;
        int Y;
    } COORD_INT;
    typedef struct {
        long X;
        long Y;
    } COORD_LONG;
#endif
