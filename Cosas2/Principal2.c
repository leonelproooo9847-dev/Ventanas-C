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

                LISTA_OBJ Lista = {0};
                CREAR_PARAMS Parametros = {0};
                Parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
                Parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 44, 12);
                Parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_SOLIDO;

                RETCrear Ret = Crear(&Parametros);

                if (Ret.RET_FUNCION != 0) {
                    char texto[100] = {0};

                    sprintf(texto, "Error Crear: %02x", Ret.RET_FUNCION);

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
                }
                Lista.OBJETO = Ret.OBJETO;
                Lista.TIPO = OBJETO_PINCEL;
                Lista.ES_DEL_SISTEMA = No;

                ZeroMemory(&Parametros, sizeof(CREAR_PARAMS));

                Parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
                Parametros.Campo_Objetos.Pincel.COLOR_RVA = NULL;
                Parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_TRAMO_NULL;

                RETCrearExt RetExt = CrearExt(&Parametros, &Lista);

                if (RetExt.RET_FUNCION_EXT != 0) {
                    char texto[100] = {0};

                    sprintf(texto, "Error CrearExt: %02x", RetExt.RET_FUNCION_EXT);

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
                }
                if (RetExt.RET_Crear.RET_FUNCION != 0) {
                    char texto[100] = {0};

                    sprintf(texto, "Error Crear 1: %02x", RetExt.RET_Crear.RET_FUNCION);

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
                }

                ZeroMemory(&Parametros, sizeof(CREAR_PARAMS));

                Parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
                Parametros.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
                Parametros.Campo_Objetos.Lapiz.ESCALAR = Si;
                Parametros.Campo_Objetos.Lapiz.GROSOR = 4;
                Parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;

                RetExt = CrearExt(&Parametros, &Lista);

                if (RetExt.RET_FUNCION_EXT != 0) {
                    char texto[100] = {0};

                    sprintf(texto, "Error CrearExt 1: %02x", RetExt.RET_FUNCION_EXT);

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
                }
                if (RetExt.RET_Crear.RET_FUNCION != 0) {
                    char texto[100] = {0};

                    sprintf(texto, "Error Crear 2: %02x", RetExt.RET_Crear.RET_FUNCION);

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
                }

                {
                    RECT Area = {
                        0, 0,
                        Escala(LARGO_VNT, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                        Escala(32, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                    };
                    FillRect(contexto, &Area, (HBRUSH)Lista.OBJETO);
                }

                OBJETOS_CTX Objetos_de_contexto = {0};
                {
                    mOBJETOS objs = {0};
                    objs.LAPIZ  = LeerListaObjetos(&Lista, 2).Lista.OBJETO;
                    objs.PINCEL = LeerListaObjetos(&Lista, 1).Lista.OBJETO;
                    RETSelecRest RetSelec = Seleccionar(
                        (MANEJADOR)contexto,
                        objs,
                        &Objetos_de_contexto
                    );

                    if (RetSelec.RET_FUNCION != 0) {
                        char texto[100] = {0};

                        sprintf(
                            texto, 
                            "Error Seleccionar: %02x\nPincel: %02x\nLapiz: %02x", 
                            RetSelec.RET_FUNCION,
                            RetSelec.Campo_fallo_de_seleccion.PINCEL,
                            RetSelec.Campo_fallo_de_seleccion.LAPIZ
                        );

                        MessageBoxA(
                            NULL,
                            texto,
                            "ERROR",
                            MB_OK | MB_ICONERROR                        
                        );

                        DestroyWindow(HandleVentana);
                        return 0;
                    }
                }

                RoundRect(
                    contexto,
                    Escala(0+1, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                    Escala(0+1, OP_ESCALAR | OP_DPIY | OP_RINT).RINT,
                    Escala(LARGO_VNT-2, OP_ESCALAR | OP_DPIX | OP_RINT).RINT, 
                    Escala(ALTO_VNT-2, OP_ESCALAR | OP_DPIY | OP_RINT).RINT,
                    Escala(REDONDEADO, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                    Escala(REDONDEADO, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                );

                {
                    RETSelecRest RetRest = Restaurar(contexto, &Objetos_de_contexto);

                    if (RetRest.RET_FUNCION != 0) {
                        char texto[100] = {0};

                        sprintf(
                            texto, 
                            "Error Seleccionar: %02x\nPincel: %02x\nLapiz: %02x", 
                            RetRest.RET_FUNCION,
                            RetRest.Campo_fallo_de_seleccion.PINCEL,
                            RetRest.Campo_fallo_de_seleccion.LAPIZ
                        );

                        MessageBoxA(
                            NULL,
                            texto,
                            "ERROR",
                            MB_OK | MB_ICONERROR                        
                        );

                        DestroyWindow(HandleVentana);
                        return 0;
                    }
                }

                U8 RetBorrar = BorrarLista(&Lista);

                if (RetBorrar != 0) {
                    char texto[100] = {0};

                    sprintf(
                        texto, 
                        "Error BorrarLista: %02x",
                        RetBorrar
                    );

                    MessageBoxA(
                        NULL,
                        texto,
                        "ERROR",
                        MB_OK | MB_ICONERROR                        
                    );

                    DestroyWindow(HandleVentana);
                    return 0;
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
