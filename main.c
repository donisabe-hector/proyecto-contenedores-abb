#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "arbol.h"

void limpiarBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int leerEnteroSeguro(const char *mensaje) {
    int valor;
    int resultado;
    while (1) {
        printf("%s", mensaje);
        resultado = scanf("%d", &valor);
        if (resultado == 1) {
            limpiarBufferEntrada();
            return valor;
        }
        printf("Entrada no valida. Por favor ingrese un numero entero.\n");
        limpiarBufferEntrada();
    }
}

float leerFlotantePositivo(const char *mensaje) {
    float valor;
    int resultado;
    while (1) {
        printf("%s", mensaje);
        resultado = scanf("%f", &valor);
        if (resultado == 1 && valor > 0.0f) {
            limpiarBufferEntrada();
            return valor;
        }
        printf("Entrada no valida. Ingrese un peso positivo en toneladas.\n");
        limpiarBufferEntrada();
    }
}

void leerCadenaNoVacia(const char *mensaje, char *destino, int tamano) {
    while (1) {
        printf("%s", mensaje);
        if (fgets(destino, tamano, stdin) != NULL) {
            size_t len = strlen(destino);
            if (len > 0 && destino[len - 1] == '\n') {
                destino[len - 1] = '\0';
                len--;
            } else {
                limpiarBufferEntrada();
            }

            bool soloEspacios = true;
            for (size_t i = 0; i < len; i++) {
                if (!isspace((unsigned char)destino[i])) {
                    soloEspacios = false;
                    break;
                }
            }

            if (len > 0 && !soloEspacios) {
                return;
            }
        }
        printf("Entrada no valida. El campo no puede estar vacio.\n");
    }
}

int seleccionarEstado(void) {
    int opcion;
    while (1) {
        printf("Seleccione el estado del contenedor:\n");
        printf("  1. Recibido\n");
        printf("  2. En almacenamiento\n");
        printf("  3. Listo para embarque\n");
        printf("  4. Despachado\n");
        opcion = leerEnteroSeguro("Opcion de estado (1-4): ");
        if (opcion >= 1 && opcion <= 4) {
            return opcion;
        }
        printf("Estado no valido. Debe elegir un valor entre 1 y 4.\n");
    }
}

void mostrarDetallesNodo(Nodo *nodo) {
    if (nodo == NULL) {
        return;
    }
    printf("----------------------------------------\n");
    printf("ID Contenedor    : %03d\n", nodo->datos.id);
    printf("Peso (toneladas) : %.2f\n", nodo->datos.peso);
    printf("Puerto de destino: %s\n", nodo->datos.puertoDestino);
    printf("Estado actual    : %s\n", obtenerTextoEstado(nodo->datos.estado));
    printf("----------------------------------------\n");
}

void mostrarMenu(void) {
    printf("\n====================================================\n");
    printf(" TERMINAL MARITIMA BUENAVENTURA - GESTION ABB\n");
    printf("====================================================\n");
    printf(" 1. Registrar nuevo contenedor (RF01, RF02)\n");
    printf(" 2. Buscar contenedor por ID (RF03)\n");
    printf(" 3. Actualizar estado de un contenedor (RF04)\n");
    printf(" 4. Mostrar estructura del arbol - Preorden (RF05)\n");
    printf(" 5. Mostrar inventario ordenado - Inorden (RF05)\n");
    printf(" 6. Contabilizar contenedores registrados (RF06)\n");
    printf(" 7. Calcular peso total registrado (RF07)\n");
    printf(" 8. Eliminar contenedor por ID (RF08)\n");
    printf(" 9. Consultar contenedores por intervalo de ID (RF09)\n");
    printf("10. Consultar anterior y posterior a un ID (RF10)\n");
    printf(" 0. Salir y liberar memoria - Postorden (RF05)\n");
    printf("====================================================\n");
}

int main(void) {
    Nodo *raiz = NULL;
    int opcion;

    srand((unsigned int)time(NULL));

    do {
        mostrarMenu();
        opcion = leerEnteroSeguro("Seleccione una opcion: ");

        switch (opcion) {
            case 1: {
                int nuevoId = generarIdUnico(raiz);
                if (nuevoId == -1) {
                    printf("Error: Capacidad maxima alcanzada (100 contenedores).\n");
                    break;
                }
                Contenedor nuevo;
                nuevo.id = nuevoId;
                printf("ID unico asignado automaticamente: %03d\n", nuevo.id);
                nuevo.peso = leerFlotantePositivo("Ingrese el peso en toneladas: ");
                leerCadenaNoVacia("Ingrese el puerto de destino: ", nuevo.puertoDestino, sizeof(nuevo.puertoDestino));
                nuevo.estado = seleccionarEstado();

                raiz = insertarContenedor(raiz, nuevo);
                printf("Contenedor registrado exitosamente.\n");
                break;
            }
            case 2: {
                if (raiz == NULL) {
                    printf("El arbol se encuentra vacio.\n");
                    break;
                }
                int idBuscar = leerEnteroSeguro("Ingrese el ID del contenedor a buscar (1-100): ");
                Nodo *encontrado = buscarContenedor(raiz, idBuscar);
                if (encontrado != NULL) {
                    printf("Contenedor encontrado:\n");
                    mostrarDetallesNodo(encontrado);
                } else {
                    printf("No existe ningun contenedor con el ID %d.\n", idBuscar);
                }
                break;
            }
            case 3: {
                if (raiz == NULL) {
                    printf("El arbol se encuentra vacio.\n");
                    break;
                }
                int idActualizar = leerEnteroSeguro("Ingrese el ID del contenedor a actualizar: ");
                Nodo *encontrado = buscarContenedor(raiz, idActualizar);
                if (encontrado == NULL) {
                    printf("No existe ningun contenedor con el ID %d.\n", idActualizar);
                    break;
                }
                printf("Estado actual: %s\n", obtenerTextoEstado(encontrado->datos.estado));
                int nuevoEstado = seleccionarEstado();
                if (actualizarEstadoContenedor(raiz, idActualizar, nuevoEstado)) {
                    printf("Estado actualizado correctamente.\n");
                }
                break;
            }
            case 4: {
                if (raiz == NULL) {
                    printf("El arbol esta vacio.\n");
                } else {
                    printf("\n--- ESTRUCTURA DEL ARBOL (RECORRIDO PREORDEN) ---\n");
                    recorrerPreorden(raiz);
                }
                break;
            }
            case 5: {
                if (raiz == NULL) {
                    printf("El arbol esta vacio.\n");
                } else {
                    printf("\n--- INVENTARIO ORDENADO POR ID (RECORRIDO INORDEN) ---\n");
                    recorrerInorden(raiz);
                }
                break;
            }
            case 6: {
                int total = contarContenedores(raiz);
                printf("Total de contenedores registrados en la terminal: %d\n", total);
                break;
            }
            case 7: {
                float pesoTotal = calcularPesoTotal(raiz);
                printf("Peso total acumulado de los contenedores: %.2f toneladas\n", pesoTotal);
                break;
            }
            case 8: {
                if (raiz == NULL) {
                    printf("El arbol esta vacio. No hay contenedores para eliminar.\n");
                    break;
                }
                int idEliminar = leerEnteroSeguro("Ingrese el ID del contenedor a eliminar: ");
                bool eliminado = false;
                raiz = eliminarContenedor(raiz, idEliminar, &eliminado);
                if (eliminado) {
                    printf("Contenedor con ID %d eliminado y propiedades del ABB conservadas.\n", idEliminar);
                } else {
                    printf("No se encontro ningun contenedor con el ID %d.\n", idEliminar);
                }
                break;
            }
            case 9: {
                if (raiz == NULL) {
                    printf("El arbol esta vacio.\n");
                    break;
                }
                int idMin = leerEnteroSeguro("Ingrese el ID minimo del intervalo: ");
                int idMax = leerEnteroSeguro("Ingrese el ID maximo del intervalo: ");
                if (idMin > idMax) {
                    printf("Intervalo no valido: el ID minimo no puede ser mayor que el maximo.\n");
                    break;
                }
                int cantidad = 0;
                float pesoAcumulado = 0.0f;
                printf("\n--- CONTENEDORES EN EL INTERVALO [%d, %d] ---\n", idMin, idMax);
                consultarPorIntervalo(raiz, idMin, idMax, &cantidad, &pesoAcumulado);
                if (cantidad == 0) {
                    printf("No se encontraron contenedores en el intervalo indicado.\n");
                } else {
                    printf("------------------------------------------------\n");
                    printf("Cantidad en intervalo : %d\n", cantidad);
                    printf("Peso acumulado        : %.2f toneladas\n", pesoAcumulado);
                }
                break;
            }
            case 10: {
                if (raiz == NULL) {
                    printf("El arbol esta vacio.\n");
                    break;
                }
                int idConsulta = leerEnteroSeguro("Ingrese el ID de referencia: ");
                Nodo *anterior = NULL;
                Nodo *posterior = NULL;
                buscarAnteriorYPosterior(raiz, idConsulta, &anterior, &posterior);

                if (anterior != NULL) {
                                        printf("Contenedor inmediatamente anterior: ID %03d (Destino: %s, Peso: %.2f ton)\n", anterior->datos.id, anterior->datos.puertoDestino, anterior->datos.peso);
                } else {
                    printf("Contenedor inmediatamente anterior: No existe.\n");
                }

                if (posterior != NULL) {
                    printf("Contenedor inmediatamente posterior: ID %03d (Destino: %s, Peso: %.2f ton)\n", posterior->datos.id, posterior->datos.puertoDestino, posterior->datos.peso);
                } else {
                    printf("Contenedor inmediatamente posterior: No existe.\n");
                }
                break;
            }
            case 0: {
                printf("Liberando memoria dinamica mediante recorrido Postorden...\n");
                recorrerPostordenLiberar(raiz);
                raiz = NULL;
                printf("Memoria liberada correctamente. Saliendo del sistema.\n");
                break;
            }
            default: {
                printf("Opcion fuera de rango. Seleccione una opcion del 0 al 10.\n");
                break;
            }
        }
    } while (opcion != 0);

    return 0;
}

                   
