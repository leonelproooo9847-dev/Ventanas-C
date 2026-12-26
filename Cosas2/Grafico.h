#ifndef GRAFICO_H
    #define GRAFICO_H
    #include "../Win/DefGeneral.h"
    #include "Manejadores.h"

    #define ColorRVA(Rojo, Verde, Azul) (U8[3]){(U8)Rojo, (U8)Verde, (U8)Azul}

    typedef enum {
        Crear_Error__Puntero_Estructura__NULL = 1,
        Crear_Error__Objeto_Invalido,

        Crear_Error__Pincel_TIPO_Invalido,
        Crear_Error__Pincel_Color__NULL,
        Crear_Error__Pincel_CreateSolidBrush,
        Crear_Error__Pincel_CreateHatchBrush,

        Crear_Error__Lapiz_TIPO_Invalido,
        Crear_Error__Lapiz_Color__NULL,
        Crear_Error__Lapiz_GROSOR_Negativo,
        Crear_Error__Lapiz_CreatePen,

        Crear_Error__Parametro_Fuente_TIPO_Invalido,
        Crear_Error__Parametro_Fuente_ALTURA_Es_Cero,
        Crear_Error__Parametro_Fuente_LARGO_Es_Negativo,
        Crear_Error__Parametro_Fuente_INCLINACION_TEXTO_Invalido,
        Crear_Error__Parametro_Fuente_INCLINACION_CARACTER_Invalido,
        Crear_Error__Parametro_Fuente_GROSOR_TIPOGRAFICO_Invalido,
        Crear_Error__Fuente_CreateFontIndirectA,

        Crear_Error__Parametro_Imagen_Puntero_RUTA__NULL,
        Crear_Error__Imagen_LoadImageA,
        Crear_ErrorNOFATAL__Imagen_Obtener_Datos,

        Crear_Error__Parametro_Region_TIPO_Invalido,
        Crear_Error__Parametro_Region_MODO_Invalido,
        Crear_Error__Parametro_Region_PUNTOS_Invalido,
        Crear_Error__Parametro_Region_CANTIDAD_DE_PUNTOS_Menor_De_3,
        Crear_Error__Region_CrearRegion,


        CrearExt_Error__LISTA_DE_OBJETOS__NULL = 1,
        CrearExt_Error__Heap_Invalido,
        CrearExt_Error__Heap__NULL,
        CrearExt_Error__Funcion_Crear_Error,


        LeerListaObjetos_Error__LISTA_DE_OBJETOS__NULL = 1,
        LeerListaObjetos_ErrorNOFATAL__Fuera_De_Indice,


        BorrarLista_Error__LISTA_DE_OBJETOS__NULL = 1,
        BorrarLista_Error__Heap_Invalido,
        BorrarLista_Error__DeleteObject__Borrado_Interrumpido,
        BorrarLista_Error__HeapFree__Borrado_Interrumpido,


        Seleccionar_Error__OBJETOS_DE_CONTEXTO__NULL = 1,
        Seleccionar_Error__SelectObject__Objeto_No_Seleccionado,


        Restaurar_Error__OBJETOS_DE_CONTEXTO__NULL = 1,
        Restaurar_Error__SelectObject__No_Restaurado
    } GraficoAPIError;

    typedef struct {
        MANEJADOR PINCEL;
        Bool_t PINCEL_CARGADO;
        MANEJADOR LAPIZ;
        Bool_t LAPIZ_CARGADO;
        MANEJADOR FUENTE;
        Bool_t FUENTE_CARGADO;
        MANEJADOR IMAGEN;
        Bool_t IMAGEN_CARGADO;
    } OBJETOS_CTX;

    #define OBJETO_PINCEL   0x01
        #define TIPO_PINCEL_SOLIDO        0x01
        #define TIPO_PINCEL_TRAMO_X       0x02
        #define TIPO_PINCEL_TRAMO_Y       0x03
        #define TIPO_PINCEL_TRAMO_XYAS    0x04
        #define TIPO_PINCEL_TRAMO_XYDE    0x05
        #define TIPO_PINCEL_TRAMO_CUAD    0x06
        #define TIPO_PINCEL_TRAMO_CUADDI  0x07
        #define TIPO_PINCEL_TRAMO_NULL    0x08
    #define OBJETO_LAPIZ    0x02
        #define TIPO_LAPIZ_SOLIDO    0x01
        #define TIPO_LAPIZ_G         0x02
        #define TIPO_LAPIZ_P         0x03
        #define TIPO_LAPIZ_GP        0x04
        #define TIPO_LAPIZ_GPP       0x05
        #define TIPO_LAPIZ_NULL      0x06
    #define OBJETO_FUENTE   0x03
        typedef enum {
            SansSerif__Arial = 0x01,
            SansSerif__Segoe_UI,
            SansSerif__Tahoma,
            SansSerif__Verdana,
            SansSerif__Calibri,
            SansSerif__Trebuchet_MS,
            SansSerif__Century_Gothic,
            Serif__Times_New_Roman,
            Serif__Georgia,
            Serif__Garamond,
            Serif__Palatino_Linotype,
            Serif__Cambria,
            Serif__Book_Antiqua,
            Serif__Constantia,
            Monospace__Consolas,
            Monospace__Courier_New,
            Monospace__Lucida_Console
        } TIPO_FUENTE;

        static \
        const  \
        char *TIPO_FUENTE_TXT[18] = {
            NULL,

            "Arial",
            "Segoe UI",
            "Tahoma",
            "Verdana",
            "Calibri",
            "Trebuchet MS",
            "Century Gothic",

            "Times New Roman",
            "Georgia",
            "Garamond",
            "Palatino Linotype",
            "Cambria",
            "Book Antiqua",
            "Constantia",

            "Consolas",
            "Courier New",
            "Lucida Console"
        };

        #define GROSOR_FUENTE_GRUESA          900
        #define GROSOR_FUENTE_EXTRANEGRITA    800
        #define GROSOR_FUENTE_NEGRITA         700
        #define GROSOR_FUENTE_SEMINEGRITA     600
        #define GROSOR_FUENTE_MEDIA           500
        #define GROSOR_FUENTE_NORMAL          400
        #define GROSOR_FUENTE_FINA            300
        #define GROSOR_FUENTE_MUYFINA         200
        #define GROSOR_FUENTE_SUPERFINA       100
    #define OBJETO_IMAGEN   0x04
        typedef struct {
            long LARGO;
            long ALTO;
            long eLARGO;
            long eALTO;
        } IMAGEN;
        typedef struct {
            IMAGEN Imagen;
            MANEJADOR hBITMAP;
        } IMAGENEXTEND;
    #define OBJETO_REGION   0x05
        
        #define TIPO_REGION_RECTANGULAR  0x01
        #define TIPO_REGION_ELIPTICA     0x02
        #define TIPO_REGION_REDONDEADA   0x03
        #define TIPO_REGION_POLIGONAL    0x04

        #define MODO_REGION_ALTERNADO    0x00
        #define MODO_REGION_GIRO         0x01


    typedef struct {
        MANEJADOR OBJETO;
        void *Siguiente;
        U8 TIPO;
        Bool_t ES_DEL_SISTEMA;
    } LISTA_OBJ;
    typedef struct {
        U8 TIPO;
        U8 *COLOR_RVA;
    } PARAMS_PINCEL;
    typedef struct {
        U8 TIPO;
        U8 *COLOR_RVA;
        int GROSOR;
        Bool_t ESCALAR;
    } PARAMS_LAPIZ;
    typedef struct {
        TIPO_FUENTE TIPO;
        int ALTURA;
        int LARGO_CARACTER;
        int INCLINACION_TEXTO;
        int INCLINACION_CARACTER;
        Bool_t CURSIVA;
        Bool_t SUBRAYADO;
        Bool_t TACHADO;
        int GROSOR_TIPOGRAFICO;
        Bool_t ESCALAR;
    } PARAMS_FUENTE;
    typedef struct {
        char *RUTA;
        IMAGEN *INFO;
    } PARAMS_IMAGEN;
    typedef struct {
        U8 TIPO;
        COORD_INT punto1;
        COORD_INT punto2;

        U16 LARGO_REDONDEADO;
        // impide negativos y si el número es muy grande\
        | tampoco alcanza para convertir un numero int en negativo.
        U16 ALTO_REDONDEADO;
        // lo mismo aquí.

        MANEJADOR PUNTOS; // decidí que sea un manejador a POINT.
        U16 CANTIDAD_DE_PUNTOS;
        // aqupi también.
        U8 MODO;
    } PARAMS_REGION;

    typedef struct {
        U8 OBJETO_A_CREAR;
        union {
            PARAMS_LAPIZ  Lapiz;
            PARAMS_PINCEL Pincel;
            PARAMS_FUENTE Fuente;
            PARAMS_IMAGEN Imagen;
            PARAMS_REGION Region;
        } Campo_Objetos;      
    } CREAR_PARAMS;


    typedef struct {
        U8 RET_FUNCION;
        MANEJADOR OBJETO;
    } RETCrear;
    typedef struct {
        RETCrear RET_Crear;
        U8 RET_FUNCION_EXT;
    } RETCrearExt;
    typedef struct {
        U8 RET_FUNCION;
        LISTA_OBJ Lista;
        size_t INDICE_ACTUAL;
    } RETLeerLista;
    typedef struct {
        U8 RET_FUNCION;
        struct {
            Bool_t PINCEL;
            Bool_t LAPIZ;
            Bool_t FUENTE;
            Bool_t IMAGEN;
        } Campo_fallo_de_seleccion;
    } RETSelecRest;

    typedef struct {
        MANEJADOR PINCEL;
        MANEJADOR LAPIZ; 
        MANEJADOR FUENTE;
        MANEJADOR IMAGEN;
    } mOBJETOS;


    RETCrear Crear(
        CREAR_PARAMS *PARAMETROS
    );

    RETCrearExt CrearExt(
        CREAR_PARAMS *PARAMETROS,
        LISTA_OBJ **LISTA_DE_OBJETOS
    );

    RETLeerLista LeerListaObjetos(
        LISTA_OBJ *LISTA_DE_OBJETOS,
        size_t INDICE
    );

    U8 BorrarLista(
        LISTA_OBJ **LISTA_DE_OBJETOS
    );

    RETSelecRest Seleccionar(
        MANEJADOR CONTEXTO,
        mOBJETOS MANEJADORES_DE_OBJETOS,
        OBJETOS_CTX *OBJETOS_DE_CONTEXTO
    );

    RETSelecRest Restaurar(
        MANEJADOR CONTEXTO,
        OBJETOS_CTX *OBJETOS_DE_CONTEXTO
    );

#endif
