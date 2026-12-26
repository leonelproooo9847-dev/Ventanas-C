#include <windows.h>
#include <windowsx.h>
#include "../Win/DefGeneral.h"
#include "Escalar.h"
#include "VNT.h"
#include "Grafico.h"
#include <stdio.h>

#define ALTO_VNT  620
#define LARGO_VNT 820

COORD_INT const Punto1VNT = {
    .X = 2,
    .Y = 2
};
COORD_INT const Punto2VNT = {
    .X = 818,
    .Y = 618
};


#define ALTO_AREA_PANEL_SUP  45
#define LARGO_AREA_PANEL_SUP (LARGO_VNT)

#define BOTON_MINIMIZAR_X (LARGO_VNT - 110)
#define BOTON_MINIMIZAR_Y (ALTO_AREA_PANEL_SUP)

#define BOTON_CERRAR_X  (LARGO_VNT - 55)
#define BOTON_CERRAR_Y  (ALTO_AREA_PANEL_SUP)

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

HBRUSH ColorPnlSup = NULL;
HBRUSH ColorFnd    = NULL;

Bool_t ESTILO_VERDE = No;

void Estilo(
    Bool_t VERDE
) {
    if (VERDE == Si) {
        ColorPnlSup = ColorPanelSuperiorV;
        ColorFnd = ColorFondoV;
    } else {
        ColorPnlSup = ColorPanelSuperiorA;
        ColorFnd = ColorFondoA;
    }
}


LISTA_OBJ *ListaEstilo = NULL;
LISTA_OBJ *Lista_1 = NULL;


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

    {
        CREAR_PARAMS parametros = {0};
        parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
        parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_SOLIDO;

        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 25, 5);
        RETCrearExt Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1;
        } else {
            ColorFondoV = (HBRUSH)Ret.RET_Crear.OBJETO;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 40, 15);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1;
        } else {
            ColorPanelSuperiorV = (HBRUSH)Ret.RET_Crear.OBJETO;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 5, 25);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1;
        } else {
            ColorFondoA = (HBRUSH)Ret.RET_Crear.OBJETO;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 15, 40);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1;
        } else {
            ColorPanelSuperiorA = (HBRUSH)Ret.RET_Crear.OBJETO;
        }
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
            BorrarLista(&ListaEstilo);
            BorrarLista(&Lista_1);
            return 1;
        }
        
        TranslateMessage(&Mensaje);
        DispatchMessageA(&Mensaje);
    }
    
    UnregisterClassA("VNT1", hInstance);
    BorrarLista(&ListaEstilo);
    BorrarLista(&Lista_1);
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
                        contexto, &area, ColorFnd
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

                { // seccion de la barra superior:
                    if (Lista_1 == NULL) {
                        CREAR_PARAMS params = {0};
                        RETCrearExt Ret;
                        params.OBJETO_A_CREAR = OBJETO_LAPIZ;
                        params.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
                        params.Campo_Objetos.Lapiz.GROSOR = 4;
                        params.Campo_Objetos.Lapiz.ESCALAR = Si;

                        params.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            if (
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                            ) {
                                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                            }
                            
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 0;
                        }
                        
                        params.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(200, 200, 200);
                        params.Campo_Objetos.Lapiz.GROSOR = 2;
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            if (
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                            ) {
                                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                            }
                            
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 0;
                        }

                        ZeroMemory(&params, sizeof(CREAR_PARAMS));

                        params.OBJETO_A_CREAR = OBJETO_PINCEL;
                        params.Campo_Objetos.Pincel.COLOR_RVA = NULL;
                        params.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_TRAMO_NULL;
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 0;
                        }

                    }

                    { // Color de la barra superior:
                        RECT area = {
                            0, 0,
                            Escala(LARGO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                            Escala(ALTO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                        };
                        FillRect(contexto, &area, ColorPnlSup);
                    }

                    {
                        OBJETOS_CTX Objetos_de_contexto = {0};
                        mOBJETOS Manejadores_de_objetos = {0};
                        RETSelecRest Ret = {0};
                        { // Lineas:
                            Manejadores_de_objetos.LAPIZ = LeerListaObjetos(Lista_1, 1).Lista.OBJETO;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
                            }

                            
                            MoveToEx(
                                contexto, 0,
                                Escala(ALTO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIY | OP_RINT).RINT,
                                NULL 
                            );
                            LineTo(
                                contexto,
                                Escala(LARGO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                                Escala(ALTO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                            );

                            MoveToEx(
                                contexto,
                                Escala(BOTON_MINIMIZAR_X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                                0, NULL
                            );
                            LineTo(
                                contexto,
                                Escala(BOTON_MINIMIZAR_X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                                Escala(BOTON_MINIMIZAR_Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                            );
                            
                            MoveToEx(
                                contexto,
                                Escala(BOTON_CERRAR_X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                                0, NULL
                            );
                            LineTo(
                                contexto,
                                Escala(BOTON_CERRAR_X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                                Escala(BOTON_CERRAR_Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                            );

                        }
                        { // Borde redondeado:
                            Manejadores_de_objetos.PINCEL = LeerListaObjetos(Lista_1, 2).Lista.OBJETO;
                            Manejadores_de_objetos.LAPIZ  = LeerListaObjetos(Lista_1, 0).Lista.OBJETO;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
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
                        }

                        Ret = Restaurar((MANEJADOR)contexto, &Objetos_de_contexto);
                        if (Ret.RET_FUNCION != 0) {
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 0;
                        }
                    }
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
                // Mejorar la posicion del mouse.
                if (posicion.POS_X > BOTON_MINIMIZAR_X && posicion.POS_X <= LARGO_AREA_PANEL_SUP-5) {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_MANO);    
                } else if (posicion.POS_X <= BOTON_MINIMIZAR_X) {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_MOVER);
                } else {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_NORMAL);
                }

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
