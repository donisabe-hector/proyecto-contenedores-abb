#ifndef ARBOL_H
#define ARBOL_H

#include <stdbool.h>

typedef enum {
    RECIBIDO = 1,
    EN_ALMACENAMIENTO = 2,
    LISTO_EMBARQUE = 3,
    DESPACHADO = 4
} EstadoContenedor;

typedef struct {
    int id;
    float peso;
    char puertoDestino[50];
    int estado;
} Contenedor;

typedef struct Nodo {
    Contenedor datos;
    struct Nodo *izquierdo;
    struct Nodo *derecho;
} Nodo;

Nodo* crearNodo(Contenedor nuevoContenedor);
Nodo* insertarContenedor(Nodo *raiz, Contenedor nuevoContenedor);
Nodo* buscarContenedor(Nodo *raiz, int id);
bool actualizarEstadoContenedor(Nodo *raiz, int id, int nuevoEstado);
Nodo* eliminarContenedor(Nodo *raiz, int id, bool *eliminado);

int generarIdUnico(Nodo *raiz);
int contarContenedores(Nodo *raiz);
float calcularPesoTotal(Nodo *raiz);

void recorrerPreorden(Nodo *raiz);
void recorrerInorden(Nodo *raiz);
void recorrerPostordenLiberar(Nodo *raiz);

void consultarPorIntervalo(Nodo *raiz, int idMin, int idMax, int *cantidad, float *pesoAcumulado);
void buscarAnteriorYPosterior(Nodo *raiz, int id, Nodo **anterior, Nodo **posterior);

const char* obtenerTextoEstado(int estado);

#endif
