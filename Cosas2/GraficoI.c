#include <windows.h>
#include <stdlib.h>
#include "Escalar.h"
#include "Grafico.h"

RETCrear Crear(
    CREAR_PARAMS *PARAMETROS
) {

    if (PARAMETROS == NULL) {
        return (RETCrear){
            .RET_FUNCION = Crear_Error__Puntero_Estructura__NULL,
            .OBJETO = NULL
        };
    }

    switch (PARAMETROS->OBJETO_A_CREAR) {
        case OBJETO_PINCEL: {
            COLORREF ColorWin = 0;
            int Tramo = 0;
            
            ColorWin = RGB(
                PARAMETROS->Campo_Objetos.Pincel.COLOR_RVA[0], 
                PARAMETROS->Campo_Objetos.Pincel.COLOR_RVA[1], 
                PARAMETROS->Campo_Objetos.Pincel.COLOR_RVA[2]
            );
            HBRUSH Pincel = NULL;
            switch (PARAMETROS->Campo_Objetos.Pincel.TIPO) {
                case TIPO_PINCEL_SOLIDO: {
                    Pincel = CreateSolidBrush(ColorWin);
                    if (Pincel == NULL) {
                        return (RETCrear){
                            .RET_FUNCION = Crear_Error__Pincel_CreateSolidBrush,
                            .OBJETO = NULL
                        };
                    }
                    return (RETCrear){
                        .RET_FUNCION = 0,
                        .OBJETO = (MANEJADOR)Pincel
                    };
                }
                case TIPO_PINCEL_TRAMO_X:
                    Tramo = HS_HORIZONTAL;
                break;
                case TIPO_PINCEL_TRAMO_Y:
                    Tramo = HS_VERTICAL;
                break;
                case TIPO_PINCEL_TRAMO_XYAS:
                    Tramo = HS_FDIAGONAL;
                break;
                case TIPO_PINCEL_TRAMO_XYDE:
                    Tramo = HS_BDIAGONAL;
                break;
                case TIPO_PINCEL_TRAMO_CUAD:
                    Tramo = HS_CROSS;
                break;
                case TIPO_PINCEL_TRAMO_CUADDI:
                    Tramo = HS_DIAGCROSS;
                break;
                case TIPO_PINCEL_TRAMO_NULL:
                    Pincel = (HBRUSH)GetStockObject(NULL_BRUSH);
                goto Camino1;
                default:
                    return (RETCrear){
                        .RET_FUNCION = Crear_Error__Pincel_TIPO_Invalido,
                        .OBJETO = NULL
                    };
            }
            Pincel = CreateHatchBrush(Tramo, ColorWin);
            
            Camino1:
            if (Pincel == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Pincel_CreateHatchBrush,
                    .OBJETO = NULL
                };
            }
            return (RETCrear){
                .RET_FUNCION = 0,
                .OBJETO = (MANEJADOR)Pincel
            };
        }
        case OBJETO_LAPIZ: {
            COLORREF ColorWin;
            int Grosor;
            int Estilo;
            ColorWin = RGB(
                PARAMETROS->Campo_Objetos.Lapiz.COLOR_RVA[0], 
                PARAMETROS->Campo_Objetos.Lapiz.COLOR_RVA[1], 
                PARAMETROS->Campo_Objetos.Lapiz.COLOR_RVA[2]
            );
            
            switch (PARAMETROS->Campo_Objetos.Lapiz.TIPO) {
                case TIPO_LAPIZ_SOLIDO:
                    Estilo = PS_SOLID;
                    Grosor = PARAMETROS->Campo_Objetos.Lapiz.GROSOR;
                    if (Grosor < 0) {
                        return (RETCrear){
                            .RET_FUNCION = Crear_Error__Lapiz_GROSOR_Negativo,
                            .OBJETO = NULL
                        };
                    }
                break;
                
                case TIPO_LAPIZ_P:
                    Estilo = PS_DOT;
                    Grosor = 1;
                break;
                case TIPO_LAPIZ_G:
                    Estilo = PS_DASH;
                    Grosor = 1;
                break;
                case TIPO_LAPIZ_GP:
                    Estilo = PS_DASHDOT;
                    Grosor = 1;
                break;
                case TIPO_LAPIZ_GPP:
                    Estilo = PS_DASHDOTDOT;
                    Grosor = 1;
                break;
                case TIPO_LAPIZ_NULL:
                    Estilo = PS_NULL;
                    Grosor = 1;
                break;
                default:
                    return (RETCrear){
                        .RET_FUNCION = Crear_Error__Lapiz_TIPO_Invalido,
                        .OBJETO = NULL
                    };
            }

            if (PARAMETROS->Campo_Objetos.Lapiz.ESCALAR == Si) {
                Grosor = Escala(Grosor, OP_ESCALAR | OP_RINT | OP_DPIX).RINT;
            }

            HPEN Lapiz = CreatePen(
                Estilo, 
                Grosor, 
                ColorWin
            );
            if (Lapiz == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Lapiz_CreatePen,
                    .OBJETO = NULL
                };
            }
            return (RETCrear){
                .RET_FUNCION = 0,
                .OBJETO = (MANEJADOR)Lapiz
            };
        }
        case OBJETO_FUENTE: {
            U8 tipo_f = PARAMETROS->Campo_Objetos.Fuente.TIPO;
            if (tipo_f < 1 || tipo_f > 17) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Fuente_TIPO_Invalido,
                    .OBJETO = NULL
                };
            }

            int Alto = PARAMETROS->Campo_Objetos.Fuente.ALTURA;
            int Largo = PARAMETROS->Campo_Objetos.Fuente.LARGO_CARACTER;
            if (Alto == 0) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Fuente_ALTURA_Es_Cero,
                    .OBJETO = NULL
                };
            }
            if (Largo < 0) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Fuente_LARGO_Es_Negativo,
                    
                    .OBJETO = NULL
                };
            }

            int InclinacionT = PARAMETROS->Campo_Objetos.Fuente.INCLINACION_TEXTO;
            int InclinacionC = PARAMETROS->Campo_Objetos.Fuente.INCLINACION_CARACTER;
            if (InclinacionT < -3600 || InclinacionT > 3600) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Fuente_INCLINACION_TEXTO_Invalido,
                    .OBJETO = NULL
                };
            }
            if (InclinacionC < -3600 || InclinacionC > 3600) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Fuente_INCLINACION_CARACTER_Invalido,
                    .OBJETO = NULL
                };
            }

            int Grosor = PARAMETROS->Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO;
            switch (Grosor)
            {
                case GROSOR_FUENTE_GRUESA:  case GROSOR_FUENTE_EXTRANEGRITA:
                case GROSOR_FUENTE_NEGRITA: case GROSOR_FUENTE_SEMINEGRITA:
                case GROSOR_FUENTE_MEDIA:   case GROSOR_FUENTE_NORMAL:
                case GROSOR_FUENTE_FINA:    case GROSOR_FUENTE_MUYFINA:
                case GROSOR_FUENTE_SUPERFINA:
                break;
                
                default:
                    return (RETCrear){
                        .RET_FUNCION = Crear_Error__Parametro_Fuente_GROSOR_TIPOGRAFICO_Invalido,
                        .OBJETO = NULL
                    };
            }

            BYTE Subrayado = FALSE;
            BYTE Cursiva = FALSE;
            BYTE Tachado = FALSE;
            if (PARAMETROS->Campo_Objetos.Fuente.SUBRAYADO == Si) {
                Subrayado = TRUE;
            }
            if (PARAMETROS->Campo_Objetos.Fuente.CURSIVA == Si) {
                Cursiva = TRUE;
            }
            if (PARAMETROS->Campo_Objetos.Fuente.TACHADO == Si) {
                Tachado = TRUE;
            }

            if (PARAMETROS->Campo_Objetos.Fuente.ESCALAR == Si) {
                Alto = Escala(Alto, OP_ESCALAR | OP_RLONG | OP_DPIY).RLONG;
                Largo = Escala(Largo, OP_ESCALAR | OP_RLONG | OP_DPIX).RLONG;
            }

            LOGFONTA ParamsFuente = {0};
            U8 i = 0;
            while (TIPO_FUENTE_TXT[tipo_f][i] != 0) {
                ParamsFuente.lfFaceName[i] = TIPO_FUENTE_TXT[tipo_f][i];
                ++i;
            }
            ParamsFuente.lfFaceName[i] = 0x00;
            ParamsFuente.lfHeight = Alto;
            ParamsFuente.lfWidth = Largo;
            ParamsFuente.lfEscapement = InclinacionT;
            ParamsFuente.lfOrientation = InclinacionC;
            ParamsFuente.lfUnderline = Subrayado;
            ParamsFuente.lfItalic = Cursiva;
            ParamsFuente.lfStrikeOut = Tachado;
            ParamsFuente.lfWeight = Grosor;
            ParamsFuente.lfCharSet = DEFAULT_CHARSET;
            ParamsFuente.lfClipPrecision = CLIP_DEFAULT_PRECIS;
            ParamsFuente.lfOutPrecision = OUT_DEFAULT_PRECIS;
            ParamsFuente.lfQuality = DEFAULT_QUALITY;
            ParamsFuente.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
            
            HFONT Fuente = CreateFontIndirectA(&ParamsFuente);

            if (Fuente == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Fuente_CreateFontIndirectA,
                    
                    .OBJETO = NULL
                };
            }
            return (RETCrear){
                .RET_FUNCION = 0,
                .OBJETO = (MANEJADOR)Fuente
            };
        }

        case OBJETO_IMAGEN: {
            char *Ruta = PARAMETROS->Campo_Objetos.Imagen.RUTA;
            if (Ruta == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Parametro_Imagen_Puntero_RUTA__NULL,
                    .OBJETO = NULL
                };
            }
            Bool_t GuardarInfo = No;
            if (PARAMETROS->Campo_Objetos.Imagen.INFO != NULL) {
                GuardarInfo = Si;
            }

            HBITMAP Imagen = (HBITMAP)LoadImageA(
                NULL,
                Ruta,
                IMAGE_BITMAP,
                0,
                0,
                LR_LOADFROMFILE
            );

            if (Imagen == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Imagen_LoadImageA,
                    .OBJETO = NULL
                };
            }

            if (GuardarInfo) {
                BITMAP Datos = {0};
                if (GetObjectA(Imagen, sizeof(BITMAP), &Datos) == 0) {
                    return (RETCrear){
                        .RET_FUNCION = Crear_ErrorNOFATAL__Imagen_Obtener_Datos,
                        .OBJETO = Imagen
                    };
                }

                IMAGEN *ptr = PARAMETROS->Campo_Objetos.Imagen.INFO;
                ptr->ALTO = Datos.bmHeight;
                ptr->LARGO = Datos.bmWidth;
                ptr->eALTO = Escala(ptr->ALTO, OP_ESCALAR | OP_RLONG | OP_DPIY).RLONG; 
                ptr->eLARGO = Escala(ptr->LARGO, OP_ESCALAR | OP_RLONG | OP_DPIX).RLONG; 
                
            }
            return (RETCrear){
                .RET_FUNCION = 0,
                .OBJETO = (MANEJADOR)Imagen
            };
        }

        case OBJETO_REGION: {
            HRGN region = NULL;
            int x1 = PARAMETROS->Campo_Objetos.Region.punto1.X;
            int y1 = PARAMETROS->Campo_Objetos.Region.punto1.Y;
            int x2 = PARAMETROS->Campo_Objetos.Region.punto2.X;
            int y2 = PARAMETROS->Campo_Objetos.Region.punto2.Y;
            switch (PARAMETROS->Campo_Objetos.Region.TIPO) {
                case TIPO_REGION_RECTANGULAR: {
                    region = CreateRectRgn(
                        x1, y1, x2, y2
                    );
                } break;
                
                case TIPO_REGION_REDONDEADA: {
                    region = CreateRoundRectRgn(
                        x1, y1, x2, y2,
                        (int)PARAMETROS->Campo_Objetos.Region.LARGO_REDONDEADO,
                        (int)PARAMETROS->Campo_Objetos.Region.ALTO_REDONDEADO
                    );
                } break;
                
                case TIPO_REGION_ELIPTICA: {
                    region = CreateEllipticRgn(
                        x1, y1, x2, y2
                    );
                } break;
                
                case TIPO_REGION_POLIGONAL: {
                    int Modo;
                    switch (PARAMETROS->Campo_Objetos.Region.MODO) {
                        case MODO_REGION_ALTERNADO:
                            Modo = ALTERNATE;
                        break;

                        case MODO_REGION_GIRO:
                            Modo = WINDING;
                        break;

                        default:
                            return (RETCrear){
                                .RET_FUNCION = Crear_Error__Parametro_Region_MODO_Invalido,
                                .OBJETO = NULL
                            };    
                    }
                    
                    POINT *Puntos;
                    if ((Puntos = PARAMETROS->Campo_Objetos.Region.PUNTOS) == NULL) {
                        return (RETCrear){
                            .RET_FUNCION = Crear_Error__Parametro_Region_PUNTOS_Invalido,
                            .OBJETO = NULL
                        }; 
                    }
                    int cantidad = PARAMETROS->Campo_Objetos.Region.CANTIDAD_DE_PUNTOS;
                    if (cantidad < 3) {
                        return (RETCrear){
                            .RET_FUNCION = Crear_Error__Parametro_Region_CANTIDAD_DE_PUNTOS_Menor_De_3,
                            .OBJETO = NULL
                        };
                    }

                    region = CreatePolygonRgn(
                        Puntos,
                        cantidad,
                        Modo
                    );
                } break;

                default:
                    return (RETCrear){
                        .RET_FUNCION = Crear_Error__Parametro_Region_TIPO_Invalido,
                        .OBJETO = NULL
                    };
            }
            if (region == NULL) {
                return (RETCrear){
                    .RET_FUNCION = Crear_Error__Region_CrearRegion,
                    .OBJETO = NULL
                };
            }
            return (RETCrear) {
                .RET_FUNCION = 0,
                .OBJETO = (MANEJADOR)region
            };
        }

        default:
            return (RETCrear){
                .RET_FUNCION = Crear_Error__Objeto_Invalido,
                .OBJETO = NULL
            };
    }

}
