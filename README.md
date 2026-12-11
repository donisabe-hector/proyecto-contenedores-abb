# Sistema de Gestión de Contenedores - Terminal Marítima de Buenaventura

Proyecto final de Estructuras de Datos en lenguaje C. El programa administra los contenedores que llegan a la terminal marítima de Buenaventura usando un Árbol Binario de Búsqueda (ABB), memoria dinámica y funciones recursivas.

## Integrante
* Nombre: HECTOR ARBEY DONISABE MEMBORA (Trabajo individual)

## Archivos del proyecto
Para mantener el código ordenado y separar la lógica del árbol del menú, dividí el proyecto en los siguientes archivos:
* `arbol.h`: Contiene las estructuras (`Contenedor` y `Nodo`), los estados permitidos y las declaraciones de las funciones.
* `arbol.c`: Aquí está la lógica del ABB (inserción, búsquedas, recorridos, eliminación y liberación de memoria).
* `main.c`: Es el archivo principal con el menú por consola y las validaciones para evitar errores si se ingresan datos no válidos.
* `evidencias/`: Carpeta con las capturas de pantalla de las pruebas hechas en mi equipo.

## Cómo compilar y ejecutar

Compilación con GCC:
```bash
gcc -Wall -Wextra -std=c11 main.c arbol.c -o contenedores.exe
```

Ejecución en Windows:
```bash
.\contenedores.exe
```

Ejecución en Linux o Mac:
```bash
./contenedores.exe
```

## Justificación de los recorridos (RF05)

* **Mostrar la estructura del árbol (Preorden):** Lo elegí porque visita primero la raíz y luego baja por la izquierda y la derecha. Así se puede ver el orden real en que quedaron acomodados los contenedores desde la raíz hacia abajo.
* **Generar el inventario ordenado (Inorden):** Como en un ABB los menores van a la izquierda y los mayores a la derecha, al recorrer izquierda, raíz y derecha, los contenedores salen ordenados de menor a mayor por su ID.
* **Liberar la memoria al salir (Postorden):** Es el recorrido seguro para borrar el árbol, ya que libera primero los hijos (izquierdo y derecho) antes de hacer `free` al nodo padre. Si se hiciera en otro orden, se perdería el enlace a los hijos y quedaría memoria sin liberar.

## Evidencias de ejecución

1. Compilación y ejecución inicial
![Compilación](evidencias/01_compilacion.png)

2. Registro de contenedores y ID único (RF01, RF02)
![Registro](evidencias/02_registro_rf01_rf02.png)

3. Búsqueda y actualización de estado (RF03, RF04)
![Búsqueda y Actualización](evidencias/03_busqueda_actualizacion_rf03_rf04.png)

4. Recorridos Preorden e Inorden (RF05)
![Recorridos](evidencias/04_recorridos_rf05.png)

5. Conteo y peso total acumulado (RF06, RF07)
![Totales](evidencias/05_totales_rf06_rf07.png)

6. Eliminación en los 3 casos del ABB (RF08)
![Eliminación](evidencias/06_eliminacion_3casos_rf08.png)

7. Consulta por intervalo y anterior/posterior (RF09, RF10)
![Consultas Especiales](evidencias/07_intervalo_anterior_posterior_rf09_rf10.png)

8. Prueba de entradas inválidas y salida del programa
![Validaciones y Salida](evidencias/08_validaciones_y_salida.png)
