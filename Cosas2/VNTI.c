#include <windows.h>
#include "VNT.h"

RETCursor Cursor(
    U8 BANDERA_OP,
    MANEJADOR MANEJADOR_DE_VNT,
    // es de tipo (void **), por lo que debe pasar la direccion del HWND
    U8 ID_CURSOR 
) {

    /*
    typedef struct {
        RET RETORNO_FUNCION;
        // contiene U8 de retorno de funcion y ADMIN_ERROR (U32) de GetLastError
        struct {
            CURSOR_POS Pantalla;
            CURSOR_POS Ventana;
            MANEJADOR CursorAnterior;
        } Campo_info;
    } RETCursor;
    */

    if (BANDERA_OP & OPCursor_OBTENER_INFO_POS) {
        HWND hVentana = (HWND)MANEJADOR_DE_VNT;
        CURSOR_POS vnt = {0};
        CURSOR_POS ptl = {0};

        POINT CursorPos;
        POINT CursorPos2;
        if (GetCursorPos(&CursorPos) == FALSE) {
            return (RETCursor){
                .RETORNO_FUNCION.RET_FUNCION = Cursor_Error__GetCursorPos,
                .RETORNO_FUNCION.RET_GetLastError = 0,
                .Campo_info.Pantalla.POS_X = 0,
                .Campo_info.Pantalla.POS_Y = 0,
                .Campo_info.Pantalla.UNIDAD_ACTUAL = 0,
                .Campo_info.Ventana.POS_X = 0,
                .Campo_info.Ventana.POS_Y = 0,
                .Campo_info.Ventana.UNIDAD_ACTUAL = 0,
                .Campo_info.CursorAnterior = NULL
            };
        }

        CursorPos2.x = CursorPos.x;
        CursorPos2.y = CursorPos.y;

        if (BANDERA_OP & OPCursor_POS_LOGICA_PTL) {
            CursorPos.x = Escala(CursorPos.x, OP_DESESCALAR | OP_RLONG | OP_DPIX).RLONG;
            CursorPos.y = Escala(CursorPos.y, OP_DESESCALAR | OP_RLONG | OP_DPIY).RLONG;
            ptl.UNIDAD_ACTUAL = UNIDAD_LOGICA;
        } else {
            ptl.UNIDAD_ACTUAL = UNIDAD_FISICA;
        }

        ptl.POS_X = CursorPos.x;
        ptl.POS_Y = CursorPos.y;

        if (
            ScreenToClient(
                hVentana, &CursorPos2
            ) == FALSE
        ) {
            return (RETCursor){
                .RETORNO_FUNCION.RET_FUNCION = Cursor_Error__ScreenToClient__ResultadoPosPantalla,
                .RETORNO_FUNCION.RET_GetLastError = 0,
                .Campo_info.Pantalla = ptl,
                .Campo_info.Ventana.POS_X = 0,
                .Campo_info.Ventana.POS_Y = 0,
                .Campo_info.Ventana.UNIDAD_ACTUAL = 0,
                .Campo_info.CursorAnterior = NULL
            };
        }

        if (BANDERA_OP & OPCursor_POS_LOGICA_VNT) {
            CursorPos2.x = Escala(CursorPos2.x, OP_DESESCALAR | OP_RLONG | OP_DPIX).RLONG;
            CursorPos2.y = Escala(CursorPos2.y, OP_DESESCALAR | OP_RLONG | OP_DPIY).RLONG;
            vnt.UNIDAD_ACTUAL = UNIDAD_LOGICA;
        } else {
            vnt.UNIDAD_ACTUAL = UNIDAD_FISICA;
        }

        vnt.POS_X = CursorPos2.x;
        vnt.POS_Y = CursorPos2.y;

        return (RETCursor){
            .RETORNO_FUNCION.RET_FUNCION = 0,
            .RETORNO_FUNCION.RET_GetLastError = 0,
            .Campo_info.Pantalla = ptl,
            .Campo_info.Ventana = vnt,
            .Campo_info.CursorAnterior = NULL
        };
    } else {
        HCURSOR CursorOS;
        switch (ID_CURSOR) {
            case Cursor_NORMAL:
                CursorOS = LoadCursorA(NULL, IDC_ARROW);   
            break;
            case Cursor_MANO:
                CursorOS = LoadCursorA(NULL, IDC_HAND);    
            break;
            case Cursor_CRUZ:
                CursorOS = LoadCursorA(NULL, IDC_CROSS);   
            break;
            case Cursor_ESPERA:
                CursorOS = LoadCursorA(NULL, IDC_WAIT);    
            break;
            case Cursor_MOVER:
                CursorOS = LoadCursorA(NULL, IDC_SIZEALL); 
            break;
            case Cursor_MOVER_X:
                CursorOS = LoadCursorA(NULL, IDC_SIZEWE);  
            break;
            case Cursor_MOVER_Y:
                CursorOS = LoadCursorA(NULL, IDC_SIZENS);  
            break;
            case Cursor_TEXTO:
                CursorOS = LoadCursorA(NULL, IDC_IBEAM);   
            break;
            default:
                CursorOS = LoadCursorA(NULL, IDC_ARROW);
        }
        if (CursorOS == NULL) {
            return (RETCursor){
                .RETORNO_FUNCION.RET_FUNCION = Cursor_Error__LoadCursorA,
                .RETORNO_FUNCION.RET_GetLastError = GetLastError(),
                .Campo_info.Pantalla.POS_X = 0,
                .Campo_info.Pantalla.POS_Y = 0,
                .Campo_info.Pantalla.UNIDAD_ACTUAL = 0,
                .Campo_info.Ventana.POS_X = 0,
                .Campo_info.Ventana.POS_Y = 0,
                .Campo_info.Ventana.UNIDAD_ACTUAL = 0,
                .Campo_info.CursorAnterior = NULL
            };
        }

        HCURSOR CursorAnterior = SetCursor(CursorOS);

        return (RETCursor){
            .RETORNO_FUNCION.RET_FUNCION = 0,
            .RETORNO_FUNCION.RET_GetLastError = 0,
            .Campo_info.Pantalla.POS_X = 0,
            .Campo_info.Pantalla.POS_Y = 0,
            .Campo_info.Pantalla.UNIDAD_ACTUAL = 0,
            .Campo_info.Ventana.POS_X = 0,
            .Campo_info.Ventana.POS_Y = 0,
            .Campo_info.Ventana.UNIDAD_ACTUAL = 0,
            .Campo_info.CursorAnterior = (MANEJADOR)CursorAnterior
        };
    }
}

RET RepintarAreaCliente(
    MANEJADOR MANEJADOR_DE_VENTANA
) {
    if (InvalidateRect((HWND)MANEJADOR_DE_VENTANA, NULL, TRUE) == FALSE) {
        return (RET){
            .RET_FUNCION = RepintarAreaCliente_Error__InvalidateRect,
            .RET_GetLastError = GetLastError()
        };
    }

    return (RET){
        .RET_FUNCION = 0,
        .RET_GetLastError = 0
    };
}
