# Evidencia 3 — Actividad Integral de Estructuras de Datos Jerárquicas

Aplicación en C++ que implementa desde cero un Heap binario genérico (`MaxHeap` y `MinHeap`), el algoritmo `Heap Sort` y un Árbol Binario de Búsqueda (`BST`) con conteo de frecuencias para analizar la bitácora de incidentes `log607-3.json`.

## Estructura de carpetas

```text
Evidence3/
├── data/
│   └── log607-3.json        # Bitácora de incidentes en formato JSON
├── include/
│   ├── BST.h                # Plantilla de Árbol Binario de Búsqueda con contador
│   ├── Heap.h               # Plantilla de Heap binario (MaxHeap/MinHeap) y Heap Sort
│   ├── NodeT.h              # Nodo genérico para el BST
│   └── Registros.h          # Estructuras IPv4 y Registro, validaciones y lectura JSON
├── src/
│   ├── main.cpp             # Programa principal y menú interactivo (Opciones 1 a 5)
│   └── tests.cpp            # Pruebas unitarias de casos de borde (Parte A)
├── output608-1.out          # Registros ordenados de mayor a menor (MaxHeap)
├── output608-2.out          # Registros ordenados de menor a mayor (MinHeap)
├── README.md                # Documentación del proyecto y enlace al video
└── ReflexEvidencia3.pdf     # Documento de evidencia, pruebas y reflexión


Instrucciones para compilar y correr
Ubícate dentro de la carpeta Evidences/Evidence3 en la terminal y ejecuta los siguientes comandos:

Pruebas unitarias (Parte A)
Compilación:
g++ -std=c++17 -Wall -Wextra src/tests.cpp -I include -o tests

Windows:
.\tests.exe


Aplicación principal (Parte B)
Compilación:
g++ -std=c++17 -Wall -Wextra src/main.cpp -I include -o evidencia3

Windows:
.\evidencia3.exe


Uso de Inteligencia Artificial

Se utilizaron asistentes de IA como apoyo durante el desarrollo para:

    Diseñar la estructura de plantillas genéricas en C++ (Heap<T, Compare> y BST<T>) con conteo de comparaciones y manejo de frecuencias.

    Estructurar las validaciones de los registros del JSON (fechas, años bisiestos, horas, IPv4 en 32 bits y mensajes no vacíos) y los casos de borde en tests.cpp.

    Depurar errores de compilación y ajustar firmas de funciones, como reemplazar la dependencia externa json.hpp por un lector propio en Registros.h y agregar el parámetro opcional de altura en heapSort.

    La generación de este markdown y edición de la estructura del documento pdf (para que se vieran más presentables las tablas)


Video explicativo:
https://youtu.be/5wWwQ6nVsbc