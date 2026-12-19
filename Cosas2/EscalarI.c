#include "Escalar.h"
#include <windows.h>

static float ESCALA_DPI_GX = 1.0;
static float ESCALA_DPI_GY = 1.0;

RET InicializarDPIVNT(
    MANEJADOR MANEJADOR_DE_VNT
) {
    UINT VALOR = GetDpiForWindow((HWND)MANEJADOR_DE_VNT);
    if (VALOR == 0) {
        return (RET){
            .RET_FUNCION = InicializarDPIVNT_Error__GetDpiForWindow,
            .RET_GetLastError = GetLastError()
        };
    }

    ESCALA_DPI_GX = (float)VALOR / 96.0;
    ESCALA_DPI_GY = (float)VALOR / 96.0;
    
    return (RET){
        .RET_FUNCION = 0,
        .RET_GetLastError = 0
    };
}

U8 InicializarDPIProc(
    MANEJADOR  Ptr_WPARAM
) {
    if (Ptr_WPARAM == NULL) return InicializarDPIProc_Error__Ptr_WPARAM__NULL;

    UINT DPI_X = LOWORD(((*((WPARAM*)(Ptr_WPARAM)))));
    UINT DPI_Y = HIWORD(((*((WPARAM*)(Ptr_WPARAM)))));

    if (DPI_X == 0 || DPI_Y == 0) {
        return InicializarDPIProc_Error__DPI_INVALIDO;
    }

    ESCALA_DPI_GX = DPI_X / 96.0;
    ESCALA_DPI_GY = DPI_Y / 96.0;

    return 0;
}

RETEscala Escala(
    double VALOR,
    U8 BANDERA_OP
) { // debe ser simple.\
    normalmente no voy a cometer un error al\
    usar mi propia función.
    RETEscala r = {0};
    Bool_t hecho = No;
    float ESCALA_REF = 0.0;
    if (BANDERA_OP&OP_DPIX) {
        ESCALA_REF = ESCALA_DPI_GX;
    } else if (BANDERA_OP&OP_DPIY) {
        ESCALA_REF = ESCALA_DPI_GY;
    } else {r.bERROR = Si;return r;} // es Booleano

    if (VALOR == 0) {return r;}

    if (BANDERA_OP&OP_ESCALAR) {
        if (BANDERA_OP&OP_RFLOAT) {
            r.RFLOAT = (float)VALOR * ESCALA_REF; hecho = Si;
        }
        if (BANDERA_OP&OP_RINT) {
            r.RINT = (int)lround(VALOR * ESCALA_REF); hecho = Si;
        }
        if (BANDERA_OP&OP_RLONG) {
            r.RLONG = lround(VALOR * ESCALA_REF); hecho = Si;
        }
        if (hecho == No){r.bERROR = Si;return r;}
    } else if (BANDERA_OP&OP_DESESCALAR) {
        if (ESCALA_REF != 0.0) {
            if (BANDERA_OP&OP_RFLOAT) {
                r.RFLOAT = (float)VALOR / ESCALA_REF; hecho = Si;
            }
            if (BANDERA_OP&OP_RINT) {
                r.RINT = (int)lround(VALOR / ESCALA_REF); hecho = Si;
            }
            if (BANDERA_OP&OP_RLONG) {
                r.RLONG = lround(VALOR / ESCALA_REF); hecho = Si;
            }
        } else {
            // opino que no es un error.
            if (BANDERA_OP&OP_RFLOAT) {
                r.RFLOAT = VALOR; hecho = Si;
            }
            if (BANDERA_OP&OP_RINT) {
                r.RINT = (int)lround(VALOR); hecho = Si;
            }
            if (BANDERA_OP&OP_RLONG) {
                r.RLONG = lround(VALOR); hecho = Si;
            }
        }
        if (hecho == No){r.bERROR = Si;return r;}
    } else {r.bERROR = Si;return r;}

    return r;
}

RET EscalarVentana(
    const ESCALAR_VNT_PARAMS *PARAMETROS
) {
    // MMANEJADOR == void **
    // MANEJADOR  == void *

    /*
    typedef struct {
        MANEJADOR MANEJADOR_DE_VNT;
        Bool_t REDONDEAR_ESQUINAS;
        Bool_t EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED;
        Bool_t INICIALIZAR_DPI;
        struct {
            MANEJADOR Ptr_WPARAM;
            MANEJADOR Ptr_LPARAM;
            Bool_t UTILIZAR_LPARAM;
        } Campo_Procedimientos;
        struct {
            int ANCHO_DE_LA_ELIPSE;
            int ALTO_DE_LA_ELIPSE;
        } Campo_redondeo;
        int POS_X;
        int POS_Y;
        int TAM_X;
        int TAM_Y;
    } ESCALAR_VNT_PARAMS;
    */
    if (PARAMETROS == NULL) 
        return (RET){
            .RET_FUNCION = EscalarVentana_Error__Parametro_NULL,
            .RET_GetLastError = 0
        };

    HWND hVentana = (HWND)(PARAMETROS->MANEJADOR_DE_VNT);

    Bool_t Redondeado = PARAMETROS->REDONDEAR_ESQUINAS;

    if (PARAMETROS->EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED == Si) {
        if (PARAMETROS->INICIALIZAR_DPI == Si) {
            if (PARAMETROS->Campo_Procedimientos.Ptr_WPARAM == NULL) 
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__Ptr_WPARAM__NULL,
                    .RET_GetLastError = 0
                };
        
            // ya se comprueba anteriormente que exista.
            U8 Error = InicializarDPIProc(PARAMETROS->Campo_Procedimientos.Ptr_WPARAM);

            if (Error != 0) {
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__Inicializar_DPI_ctx,
                    .RET_GetLastError = 0
                };
            }
        }

        WINBOOL Resultado_SetWindowsPos = 0;
        if (PARAMETROS->Campo_Procedimientos.UTILIZAR_LPARAM == Si) {
            if (PARAMETROS->Campo_Procedimientos.Ptr_LPARAM == NULL) 
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__Ptr_LPARAM__NULL,
                    .RET_GetLastError = 0
                };
            
            RECT* Ptr_Nueva_Rect = (RECT*)(*((LPARAM*)(PARAMETROS->Campo_Procedimientos.Ptr_LPARAM)));

            if (Ptr_Nueva_Rect == NULL) {
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__LPARAM__NULL,
                    .RET_GetLastError = 0
                };
            }

            Resultado_SetWindowsPos = SetWindowPos(
                hVentana,
                NULL,
                Ptr_Nueva_Rect->left,
                Ptr_Nueva_Rect->top,
                Ptr_Nueva_Rect->right - Ptr_Nueva_Rect->left,
                Ptr_Nueva_Rect->bottom - Ptr_Nueva_Rect->top,
                SWP_NOZORDER | SWP_NOACTIVATE
            );
        } else {
            Resultado_SetWindowsPos = SetWindowPos(
                hVentana,
                NULL,
                (Escala((PARAMETROS->POS_X), OP_ESCALAR | OP_RINT | OP_DPIX)).RINT,
                (Escala((PARAMETROS->POS_Y), OP_ESCALAR | OP_RINT | OP_DPIY)).RINT,
                (Escala((PARAMETROS->TAM_X), OP_ESCALAR | OP_RINT | OP_DPIX)).RINT,
                (Escala((PARAMETROS->TAM_Y), OP_ESCALAR | OP_RINT | OP_DPIY)).RINT,
                SWP_NOZORDER | SWP_NOACTIVATE
            );
        }
        
        if (Resultado_SetWindowsPos == 0) {
            DWORD Error = GetLastError();
            return (RET){
                .RET_FUNCION = EscalarVentana_Error__SetWindowPos,
                .RET_GetLastError = Error
            };
        }
    } else {
        if (PARAMETROS->INICIALIZAR_DPI == Si) {
            RET Error = InicializarDPIVNT(PARAMETROS->MANEJADOR_DE_VNT);

            if (Error.RET_FUNCION != 0) {
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__Inicializar_DPI,
                    .RET_GetLastError = Error.RET_GetLastError
                };
            }
        }

        if (
            SetWindowPos(
                hVentana,
                NULL,
                (Escala((PARAMETROS->POS_X), OP_ESCALAR | OP_RINT | OP_DPIX)).RINT,
                (Escala((PARAMETROS->POS_Y), OP_ESCALAR | OP_RINT | OP_DPIY)).RINT,
                (Escala((PARAMETROS->TAM_X), OP_ESCALAR | OP_RINT | OP_DPIX)).RINT,
                (Escala((PARAMETROS->TAM_Y), OP_ESCALAR | OP_RINT | OP_DPIY)).RINT,
                SWP_NOZORDER | SWP_NOACTIVATE
            ) == 0
        ) {
            DWORD Error = GetLastError();
            return (RET){
                .RET_FUNCION = EscalarVentana_Error__SetWindowPos,
                .RET_GetLastError = Error
            };
        }
    }

    if (Redondeado == Si) {
        RECT rectangulo;
        if (
            GetWindowRect(hVentana, &rectangulo) == FALSE
        ) {
            DWORD Error = GetLastError();
            return (RET){
                .RET_FUNCION = EscalarVentana_Error__GetWindowRect,
                .RET_GetLastError = Error
            };
        }

        HRGN Region = CreateRoundRectRgn(
            0,
            0,
            rectangulo.right - rectangulo.left,
            rectangulo.bottom - rectangulo.top,
            (Escala((PARAMETROS->Campo_redondeo.ANCHO_DE_LA_ELIPSE), OP_ESCALAR | OP_RINT | OP_DPIX)).RINT,
            (Escala((PARAMETROS->Campo_redondeo.ALTO_DE_LA_ELIPSE), OP_ESCALAR | OP_RINT | OP_DPIY)).RINT
        );

        if (Region != NULL) {
            if (SetWindowRgn(hVentana, Region, TRUE) == 0) {
                DWORD Error = GetLastError();
                DeleteObject(Region);
                return (RET){
                    .RET_FUNCION = EscalarVentana_Error__SetWindowRgn,
                    .RET_GetLastError = Error
                };
            }
        } else {
            return (RET){
                .RET_FUNCION = EscalarVentana_Error__CreateRoundRectRgn,
                .RET_GetLastError = GetLastError()
            };
        }
    }

    return (RET){
        .RET_FUNCION = 0,
        .RET_GetLastError = 0
    };
}
