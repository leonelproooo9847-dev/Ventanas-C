#include <windows.h>
#include <windowsx.h>
#include "../Win/DefGeneral.h"
#include "Escalar.h"
#include "VNT.h"
#include "Grafico.h"
#include <stdio.h>

#define ALTO_VNT  620
#define LARGO_VNT 820

#define ALTO_AREA_PANEL_SUP  45
#define LARGO_AREA_PANEL_SUP (LARGO_VNT)

#define INICIO_ALTO_AREA_CLIENTE (ALTO_AREA_PANEL_SUP)
#define ALTO_AREA_CLIENTE (ALTO_VNT - ALTO_AREA_PANEL_SUP)
#define LARGO_AREA_CLIENTE  (LARGO_VNT)

#define REDONDEADO 35

LRESULT CALLBACK Procedimientos(
    HWND HandleVentana,
    UINT Mensaje,
    WPARAM wParam,
    LPARAM lParam
);

HBRUSH ColorFondoA = NULL;
HBRUSH ColorFondoV = NULL;

// para elegir estilos:

HBRUSH ColorPanelSuperiorA = NULL;
HBRUSH ColorPanelSuperiorV = NULL;

HBRUSH ClorPnlSup = NULL;
HBRUSH ClorFnd    = NULL;

Bool_t ESTILO_VERDE = No;

void Estilo(
    Bool_t VERDE
) {
    if (VERDE == Si) {
        ClorPnlSup = ColorPanelSuperiorV;
        ClorFnd = ColorFondoV;
    } else {
        ClorPnlSup = ColorPanelSuperiorA;
        ClorFnd = ColorFondoA;
    }
}






int WinMain(
    HINSTANCE hInstance, 
    HINSTANCE hPrevInstance, 
    LPSTR lpCmdLine, 
    int nShowCmd
) {
    SetProcessDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    );

    WNDCLASSEXA Clase = {0};

    Clase.cbSize = sizeof(WNDCLASSEXA);
    Clase.lpszClassName = "VNT1";
    Clase.lpfnWndProc = Procedimientos;
    Clase.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    Clase.hInstance = hInstance;

    ATOM Registro = RegisterClassExA(&Clase);

    if (Registro == 0) {
        return 1;
    }

    HWND Ventana = CreateWindowExA(
        0,
        "VNT1",
        NULL,
        WS_POPUP,
        0,
        0,
        0,
        0,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (Ventana == NULL) {
        UnregisterClassA("VNT1", hInstance);
        return 1;
    }

    {
        MMANEJADOR mVentana = (MANEJADOR)Ventana;
        ESCALAR_VNT_PARAMS params = {0};
        params.POS_X = 130;
        params.POS_Y = 80;
        params.TAM_X = LARGO_VNT;
        params.TAM_Y = ALTO_VNT;
        params.REDONDEAR_ESQUINAS = Si;
        params.INICIALIZAR_DPI = Si;
        params.EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED = No;
        params.MANEJADOR_DE_VNT = mVentana;
        params.Campo_redondeo.ALTO_DE_LA_ELIPSE = REDONDEADO;
        params.Campo_redondeo.ANCHO_DE_LA_ELIPSE = REDONDEADO;
    
        RET Salida = EscalarVentana(&params);
        
        if (Salida.RET_FUNCION != 0) {
            char texto[100] = {0};

            sprintf(texto, "Error EscalarVentana:\nRet: %x\nErrOs: %lu", Salida.RET_FUNCION, Salida.RET_GetLastError);

            MessageBoxA(
                NULL,
                texto,
                "ERROR",
                MB_OK | MB_ICONERROR
            );

            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1;
        }
    }

    
    
    
    ColorFondoA = CreateSolidBrush(RGB(0, 5, 25));
    if (ColorFondoA == NULL) {
        DestroyWindow(Ventana);
        UnregisterClassA("VNT1", hInstance);
        return 1;
    }

    ColorPanelSuperiorA = CreateSolidBrush(RGB(0, 0, 10));
    if (ColorPanelSuperiorA == NULL) {

        DestroyWindow(Ventana);
        UnregisterClassA("VNT1", hInstance);
        DeleteObject(ColorFondoA);
        return 1;
    }

    ColorFondoV = CreateSolidBrush(RGB(0, 25, 5));
    if (ColorFondoV == NULL) {
        DestroyWindow(Ventana);
        UnregisterClassA("VNT1", hInstance);
        DeleteObject(ColorFondoA);
        DeleteObject(ColorPanelSuperiorA);
        return 1;
    }

    ColorPanelSuperiorV = CreateSolidBrush(RGB(0, 10, 0));
    if (ColorPanelSuperiorV == NULL) {

        DestroyWindow(Ventana);
        UnregisterClassA("VNT1", hInstance);
        DeleteObject(ColorFondoA);
        DeleteObject(ColorPanelSuperiorA);
        DeleteObject(ColorFondoV);
        return 1;
    }

    Estilo(Si);

    ShowWindow(Ventana, nShowCmd);

    MSG Mensaje;

    while (1) {
        WINBOOL Salida = GetMessageA(&Mensaje, NULL, 0, 0);

        if (Salida == 0) {
            break;
        } else if (Salida < 0) {
            DWORD Error = GetLastError();

            char texto[100] = {0};

            sprintf(texto, "Error GetMessageA:\nErrOs: %lu", Error);

            MessageBoxA(
                NULL,
                texto,
                "ERROR",
                MB_OK | MB_ICONERROR
            );

            DestroyWindow(Ventana);

            UnregisterClassA("VNT1", hInstance);
            DeleteObject(ColorFondoA);
            DeleteObject(ColorPanelSuperiorA);
            DeleteObject(ColorFondoV);
            DeleteObject(ColorPanelSuperiorV);
            return 1;
        }

        TranslateMessage(&Mensaje);
        DispatchMessageA(&Mensaje);
    }

    UnregisterClassA("VNT1", hInstance);
    DeleteObject(ColorFondoA);
    DeleteObject(ColorPanelSuperiorA);
    DeleteObject(ColorFondoV);
    DeleteObject(ColorPanelSuperiorV);
    return 1;
}















LRESULT CALLBACK Procedimientos(
    HWND HandleVentana,
    UINT Mensaje,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (Mensaje)
    {
        case WM_DPICHANGED: {
            ESCALAR_VNT_PARAMS params = {
                .MANEJADOR_DE_VNT = (MANEJADOR)HandleVentana,
                .INICIALIZAR_DPI = Si,
                .REDONDEAR_ESQUINAS = Si,
                .Campo_redondeo.ALTO_DE_LA_ELIPSE = REDONDEADO,
                .Campo_redondeo.ANCHO_DE_LA_ELIPSE = REDONDEADO,
                .EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED = Si,
                .Campo_Procedimientos.Ptr_LPARAM = &lParam,
                .Campo_Procedimientos.Ptr_WPARAM = &wParam,
                .Campo_Procedimientos.UTILIZAR_LPARAM = Si
            };
            RET Error = EscalarVentana(&params);

            if (Error.RET_FUNCION != 0) {
                char texto[100] = {0};

                sprintf(texto, "Error EscalarVentana:\nRet: %x\nErrOs: %lu", Error.RET_FUNCION, Error.RET_GetLastError);

                MessageBoxA(
                    NULL,
                    texto,
                    "ERROR",
                    MB_OK | MB_ICONERROR
                );

                DestroyWindow(HandleVentana);
                return 0;
            }
        } return 0;
        
        case WM_PAINT: {
            PAINTSTRUCT pintura = {0};

            HDC contexto =
            BeginPaint(HandleVentana, &pintura);
                /* NIVEL DE PRIORIDAD DE PINTADO */
                { // NIVEL: Bajo
                    RECT area = {
                        0, 0,
                        Escala(LARGO_VNT, OP_ESCALAR | OP_RINT | OP_DPIX).RINT,
                        Escala(ALTO_VNT, OP_ESCALAR | OP_RINT | OP_DPIY).RINT,
                    };

                    

                    FillRect(
                        contexto, &area, ClorFnd
                    );
                }

                /*  NIVEL: Intermedio en donde se separará en distintos
                    estados (declarados globalmente) en donde se indicará los
                    escenarios en donde se encuentra el juego para mostrar. (Apenas una idea)

                    Cómo creo que sería:

                    if (ESTADO_GLOBAL == ESCN_MENU_PRINCIPAL) {
                        // dentro abría sub estado en el contexto del estado global:
                        ...

                        if (SUBESTADO_GLOBAL == AJUSTES) {
                            ...
                        } else if (SUBESTADO_GLOBAL == EASTEREGG) {
                            ...
                        } else if (SUBESTADO_GLOBAL == MENU) {
                            ...
                        } else if (SUBESTADO_GLOBAL == PREMIOS) {
                            ...
                        }

                        ...
                    } else if (ESTADO_GLOBAL == ESCN_JUEGO) {
                        ...
                    } else if (ESTADO_GLOBAL == ESCN_ANIMACIONES) {
                        // pero para esto debería reemplazar el ciclo de vida
                        // de la aplicación en WinMain
                    }
                */

                { // NIVEL: Superior
                    RECT area = {
                        0, 0,
                        Escala(LARGO_AREA_PANEL_SUP, OP_ESCALAR | OP_RINT | OP_DPIX).RINT,
                        Escala(ALTO_AREA_PANEL_SUP, OP_ESCALAR | OP_RINT | OP_DPIY).RINT,
                    };

                    FillRect(
                        contexto, &area, ClorPnlSup
                    );
                    /*  Aquí estaría la barra superior para salir del juego,
                        minimizarlo o ver su nombre o estado actual (si es que 
                        le coloco un modo depurador al juego).
                    */
                }
                {
                    CREAR_PARAMS params = {0};
                    params.OBJETO_A_CREAR = OBJETO_PINCEL;
                    params.Campo_Objetos.Pincel.COLOR_RVA = RVAColor(0, 0, 0);
                    params.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_TRAMO_NULL;
                    RETCrear retorno_1 = Crear(&params);
                    if (retorno_1.RET_FUNCION != 0) {
                        DestroyWindow(HandleVentana);
                        return 0;
                    }
                    HBRUSH pincel_ = (HBRUSH)retorno_1.OBJETO;
                    for (int i = 0; i < sizeof(CREAR_PARAMS); i++) {
                        *(((U8*)(&params))+i) = 0;
                    }
                    params.OBJETO_A_CREAR = OBJETO_LAPIZ;
                    params.Campo_Objetos.Lapiz.COLOR_RVA = RVAColor(20, 20, 20);
                    params.Campo_Objetos.Lapiz.ESCALAR = Si;
                    params.Campo_Objetos.Lapiz.GROSOR = 5;
                    params.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
                    retorno_1 = Crear(&params);
                    if (retorno_1.RET_FUNCION != 0) {
                        DestroyWindow(HandleVentana);
                        return 0;
                    }
                    HPEN lapiz_ = (HPEN)retorno_1.OBJETO;

                    HGDIOBJ PincelAnterior = SelectObject(contexto, (HBRUSH)pincel_);
                    HGDIOBJ LapizAnterior = SelectObject(contexto, (HPEN)lapiz_);

                    int num = 3;

                    RoundRect(
                        contexto,
                        2, 2,
                        Escala(LARGO_VNT-num, OP_ESCALAR | OP_RINT | OP_DPIX).RINT,
                        Escala(ALTO_VNT-num, OP_ESCALAR | OP_RINT | OP_DPIY).RINT,
                        REDONDEADO,
                        REDONDEADO
                    );

                    SelectObject(contexto, (HBRUSH)PincelAnterior);
                    SelectObject(contexto, (HPEN)LapizAnterior);

                    DeleteObject(pincel_);
                    DeleteObject(lapiz_);
                }

                // NIVEL: ExtraSuperior si algún día haga un cursor personalizado.

            EndPaint(HandleVentana, &pintura);
        } return 0;

        case WM_SETCURSOR: {

            RETCursor retorno = {0};

            retorno = Cursor(
                OPCursor_OBTENER_INFO_POS | 
                OPCursor_POS_LOGICA_VNT, 
                (MANEJADOR)HandleVentana, 
                0
            );

            if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                return FALSE;
            }
            CURSOR_POS posicion = retorno.Campo_info.Ventana;

            if (posicion.POS_Y < ALTO_AREA_PANEL_SUP) {
                retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_MOVER);
                if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                    return FALSE;
                }
            } else {
                retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_NORMAL);
                if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                    return FALSE;
                }
            }
        } return TRUE;

        case WM_DESTROY: {
            PostQuitMessage(0);
        } return 0;
    
        default:
            return DefWindowProcA(
                HandleVentana,
                Mensaje,
                wParam,
                lParam
            );
    }
}
