#ifndef PROPIEDADES_VNT_H
    #define PROPIEDADES_VNT_H
    #include "../Win/DefGeneral.h"
    #include "Manejadores.h"
    #include "Escalar.h"

    #define OPCursor_OBTENER_INFO_POS   0x01
    #define OPCursor_CAMBIAR_CURSOR     0x02
    #define OPCursor_POS_LOGICA_PTL    0x04
    // se usa solo con OPCursor_OBTENER_INFO_POS
    #define OPCursor_POS_LOGICA_VNT    0x08
    // se usa solo con OPCursor_OBTENER_INFO_POS
    // ambos se pueden combinar.

    #define Cursor_NORMAL       0x01
    #define Cursor_MANO         0x02
    #define Cursor_CRUZ         0x03
    #define Cursor_ESPERA       0x04
    #define Cursor_MOVER        0x05
    #define Cursor_MOVER_Y      0x06
    #define Cursor_MOVER_X      0x07
    #define Cursor_TEXTO        0x08

    #define UNIDAD_FISICA OP_DESESCALAR
    #define UNIDAD_LOGICA OP_ESCALAR

    typedef enum {
        Cursor_Error__GetCursorPos = 0x01,
        Cursor_Error__ScreenToClient__ResultadoPosPantalla,
        Cursor_Error__LoadCursorA,

        RepintarAreaCliente_Error__InvalidateRect = 0x01
    } ErrorVNTH;
    

    typedef struct {
        long POS_X;
        long POS_Y;
        U8 UNIDAD_ACTUAL;
    } CURSOR_POS;

    typedef struct {
        RET RETORNO_FUNCION;
        // contiene U8 de retorno de funcion y ADMIN_ERROR (U32) de GetLastError
        struct {
            CURSOR_POS Pantalla;
            CURSOR_POS Ventana;
            MANEJADOR CursorAnterior;
        } Campo_info;
    } RETCursor;

    RETCursor Cursor(
        U8 BANDERA_OP,
        MANEJADOR MANEJADOR_DE_VNT,
        // es de tipo (void **), por lo que debe pasar la direccion del HWND
        U8 ID_CURSOR 
    );

    RET RepintarAreaCliente(
        MANEJADOR MANEJADOR_DE_VENTANA
    );

#endif
