#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbol.h"

Nodo* crearNodo(Contenedor nuevoContenedor) {
    Nodo *nuevoNodo = (Nodo*) malloc(sizeof(Nodo));
    if (nuevoNodo != NULL) {
        nuevoNodo->datos = nuevoContenedor;
        nuevoNodo->izquierdo = NULL;
        nuevoNodo->derecho = NULL;
    }
    return nuevoNodo;
}

Nodo* insertarContenedor(Nodo *raiz, Contenedor nuevoContenedor) {
    if (raiz == NULL) {
        return crearNodo(nuevoContenedor);
    }

    if (nuevoContenedor.id < raiz->datos.id) {
        raiz->izquierdo = insertarContenedor(raiz->izquierdo, nuevoContenedor);
    } else if (nuevoContenedor.id > raiz->datos.id) {
        raiz->derecho = insertarContenedor(raiz->derecho, nuevoContenedor);
    }

    return raiz;
}

Nodo* buscarContenedor(Nodo *raiz, int id) {
    if (raiz == NULL || raiz->datos.id == id) {
        return raiz;
    }

    if (id < raiz->datos.id) {
        return buscarContenedor(raiz->izquierdo, id);
    }

    return buscarContenedor(raiz->derecho, id);
}

bool actualizarEstadoContenedor(Nodo *raiz, int id, int nuevoEstado) {
    Nodo *encontrado = buscarContenedor(raiz, id);
    if (encontrado == NULL) {
        return false;
    }
    encontrado->datos.estado = nuevoEstado;
    return true;
}

int generarIdUnico(Nodo *raiz) {
    int idGenerado;
    int intentos = 0;

    if (contarContenedores(raiz) >= 100) {
        return -1;
    }

    do {
        idGenerado = (rand() % 100) + 1;
        intentos++;
    } while (buscarContenedor(raiz, idGenerado) != NULL && intentos < 1000);

    if (buscarContenedor(raiz, idGenerado) != NULL) {
        for (int i = 1; i <= 100; i++) {
            if (buscarContenedor(raiz, i) == NULL) {
                return i;
            }
        }
        return -1;
    }

    return idGenerado;
}

const char* obtenerTextoEstado(int estado) {
    switch (estado) {
        case RECIBIDO:
            return "Recibido";
        case EN_ALMACENAMIENTO:
            return "En almacenamiento";
        case LISTO_EMBARQUE:
            return "Listo para embarque";
        case DESPACHADO:
            return "Despachado";
        default:
            return "Desconocido";
    }
}

void imprimirContenedor(Contenedor c) {
    printf("ID: %03d | Peso: %7.2f ton | Destino: %-20s | Estado: %s\n",
           c.id, c.peso, c.puertoDestino, obtenerTextoEstado(c.estado));
}

void recorrerPreorden(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    imprimirContenedor(raiz->datos);
    recorrerPreorden(raiz->izquierdo);
    recorrerPreorden(raiz->derecho);
}

void recorrerInorden(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    recorrerInorden(raiz->izquierdo);
    imprimirContenedor(raiz->datos);
    recorrerInorden(raiz->derecho);
}

void recorrerPostordenLiberar(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    recorrerPostordenLiberar(raiz->izquierdo);
    recorrerPostordenLiberar(raiz->derecho);
    free(raiz);
}

int contarContenedores(Nodo *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contarContenedores(raiz->izquierdo) + contarContenedores(raiz->derecho);
}

float calcularPesoTotal(Nodo *raiz) {
    if (raiz == NULL) {
        return 0.0f;
    }
    return raiz->datos.peso + calcularPesoTotal(raiz->izquierdo) + calcularPesoTotal(raiz->derecho);
}

Nodo* encontrarMinimo(Nodo *raiz) {
    Nodo *actual = raiz;
    while (actual != NULL && actual->izquierdo != NULL) {
        actual = actual->izquierdo;
    }
    return actual;
}

Nodo* eliminarContenedor(Nodo *raiz, int id, bool *eliminado) {
    if (raiz == NULL) {
        return NULL;
    }

    if (id < raiz->datos.id) {
        raiz->izquierdo = eliminarContenedor(raiz->izquierdo, id, eliminado);
    } else if (id > raiz->datos.id) {
        raiz->derecho = eliminarContenedor(raiz->derecho, id, eliminado);
    } else {
        *eliminado = true;

        if (raiz->izquierdo == NULL && raiz->derecho == NULL) {
            free(raiz);
            return NULL;
        }

        if (raiz->izquierdo == NULL) {
            Nodo *temporal = raiz->derecho;
            free(raiz);
            return temporal;
        }

        if (raiz->derecho == NULL) {
            Nodo *temporal = raiz->izquierdo;
            free(raiz);
            return temporal;
        }

        Nodo *sucesor = encontrarMinimo(raiz->derecho);
        raiz->datos = sucesor->datos;
        bool dummy = false;
        raiz->derecho = eliminarContenedor(raiz->derecho, sucesor->datos.id, &dummy);
    }

    return raiz;
}

void consultarPorIntervalo(Nodo *raiz, int idMin, int idMax, int *cantidad, float *pesoAcumulado) {
    if (raiz == NULL) {
        return;
    }

    if (raiz->datos.id > idMin) {
        consultarPorIntervalo(raiz->izquierdo, idMin, idMax, cantidad, pesoAcumulado);
    }

    if (raiz->datos.id >= idMin && raiz->datos.id <= idMax) {
        imprimirContenedor(raiz->datos);
        (*cantidad)++;
        (*pesoAcumulado) += raiz->datos.peso;
    }

    if (raiz->datos.id < idMax) {
        consultarPorIntervalo(raiz->derecho, idMin, idMax, cantidad, pesoAcumulado);
    }
}

void buscarAnteriorYPosterior(Nodo *raiz, int id, Nodo **anterior, Nodo **posterior) {
    Nodo *actual = raiz;
    *anterior = NULL;
    *posterior = NULL;

    while (actual != NULL) {
        if (actual->datos.id < id) {
            *anterior = actual;
            actual = actual->derecho;
        } else if (actual->datos.id > id) {
            *posterior = actual;
            actual = actual->izquierdo;
        } else {
            if (actual->izquierdo != NULL) {
                Nodo *temp = actual->izquierdo;
                while (temp->derecho != NULL) {
                    temp = temp->derecho;
                }
                *anterior = temp;
            }
            if (actual->derecho != NULL) {
                Nodo *temp = actual->derecho;
                while (temp->izquierdo != NULL) {
                    temp = temp->izquierdo;
                }
                *posterior = temp;
            }
            break;
        }
    }
}
