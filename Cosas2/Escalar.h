#ifndef ESCALAR_H
    #define ESCALAR_H
    #include "../Win/DefGeneral.h"
    #include "Manejadores.h"
    #include <math.h>

    #define OP_ESCALAR      0x01
    #define OP_DESESCALAR   0x02
    #define OP_RFLOAT       0x04
    #define OP_RINT         0x08
    #define OP_RLONG        0x10
    #define OP_DPIX         0x40
    #define OP_DPIY         0x80

    typedef enum {
        InicializarDPIVNT_Error__GetDpiForWindow = 0x01,

        EscalarVentana_Error__Parametro_NULL = 0x01,
        EscalarVentana_Error__Ptr_WPARAM__NULL,
        EscalarVentana_Error__Inicializar_DPI_ctx,
        EscalarVentana_Error__Ptr_LPARAM__NULL,
        EscalarVentana_Error__LPARAM__NULL,
        EscalarVentana_Error__SetWindowPos,
        EscalarVentana_Error__Inicializar_DPI,
        EscalarVentana_Error__GetWindowRect,
        EscalarVentana_Error__SetWindowRgn,
        EscalarVentana_Error__CreateRoundRectRgn,

        InicializarDPIProc_Error__Ptr_WPARAM__NULL = 0x01,
        InicializarDPIProc_Error__DPI_INVALIDO
    } ErrorEscalarH;

    typedef struct {
        int RINT;
        long RLONG;
        float RFLOAT;
        Bool_t bERROR;
    } RETEscala;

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

    RET InicializarDPIVNT(
        MANEJADOR MANEJADOR_DE_VNT
    );
    U8 InicializarDPIProc(
        MANEJADOR PUNTERO_WPARAM
    );
    RETEscala Escala(
        double VALOR,
        U8 BANDERA_OP
    );
    RET EscalarVentana(
        const ESCALAR_VNT_PARAMS *PARAMETROS
    );
#endif
