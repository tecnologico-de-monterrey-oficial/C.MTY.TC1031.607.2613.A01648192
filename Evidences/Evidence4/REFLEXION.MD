Evidencia 4
Programa en C++ para consultar rutas de tren y carro entre 85 ciudades europeas usando EuropeCities2026.csv, con tabla hash con encadenamiento y rehash (HashTable.h), MinHeap propio (MinHeap.h), grafo dirigido (Graph.h), Merge Sort (Sorts.h) y validacion/normalizacion (Ruta.h).

Nota: output602-3.out y output602-4.out se generaron usando Ankara como ciudad inicial.

Compilar y correr

g++ -std=c++17 tests.cpp -o tests
.\tests.exe

g++ -std=c++17 main.cpp -o evidencia4
.\evidencia4.exe


Carga y validacion del CSV

Linea 44 descartada: ciudad origen o destino vacia, o son la misma ciudad
Linea 55 descartada: datos de tren invalidos
Linea 68 descartada: no tiene exactamente 6 campos
Linea 103 descartada: ciudad origen o destino vacia, o son la misma ciudad
Linea 118 descartada: datos de tren invalidos
Linea 191 descartada: conexion duplicada (Riga -> Tallinn)
Linea 236 descartada: vienen vacios los datos de tren y de carro

Resumen de carga:
Renglones leidos: 237
Renglones validos: 230
Renglones descartados: 7
Numero de ciudades: 85

Estadisticas de la tabla hash:
Tamano tabla (m): 197
Elementos (n): 85
Factor de carga (alpha): 0.431472
Casillas vacias: 127
Lista mas larga: 3
Rehashes realizados: 4


Experimento B.3

1) Tabla con funcion polinomial base 31:
Tamano tabla (m): 197
Elementos (n): 85
Factor de carga (alpha): 0.431472
Casillas vacias: 127
Lista mas larga: 3
Rehashes realizados: 4
Comparaciones promedio (busqueda exitosa): 1.2

2) Tabla con h(k) = k[0] mod m:
Tamano tabla (m): 197
Elementos (n): 85
Factor de carga (alpha): 0.431472
Casillas vacias: 176
Lista mas larga: 15
Rehashes realizados: 4
Comparaciones promedio (busqueda exitosa): 3.64706


Casos de opcion 4

Lisboa -> Helsinki:

Tren mas corta: 4691 km, 63:50, 15 tramos.

Tren mas rapida: 5642 km, 46:51, 14 tramos.

Carro mas corta / mas rapida: 5207 km, 55:57, 11 tramos.

Barcelona -> Sevilla vs Sevilla -> Barcelona:

Barcelona -> Sevilla: tren mas corta 550 km (5:40), tren mas rapida 1099 km (5:20), carro 994 km (9:49).

Sevilla -> Barcelona: tren mas corta 550 km (5:40), tren mas rapida 1099 km (5:05), carro mas corta 993 km (10:16) y mas rapida 1056 km (9:20).

Madrid -> Dubrovnik: sin ruta en tren; en carro 2719 km, 32:22, 10 tramos.

Madrid -> Reykjavik: sin ruta ni en tren ni en carro.

Ciudad en linea descartada (Graz, linea 68): La ciudad 'Graz' no existe en el grafo. Intenta de nuevo.

Rutas corta y rapida distintas:

Ankara -> Lyon: tren mas corta 3291 km (49:32) vs mas rapida 3323 km (47:12); carro mas corta 2934 km (35:26) vs mas rapida 2991 km (34:41).

Madrid -> Paris: tren mas corta 1189 km (9:49) vs mas rapida 1739 km (9:23); carro 1250 km (13:00).

Uso de IA
    Use IA (Gemini) para organizar los archivos .h y .cpp, revisar validaciones del CSV y ajustar pruebas unitarias como las relajaciones en tests.cpp. me hizo todo el debuggin y me ayudó muchísimo arreglando fallas de borrar en Graph.h
    Además, lo ocupé para organizar muy bien los outputs y lo que salía en menú y en terminal.
    Lo ocupé para formatear el código, el archivo PDF y este REFLEXION.md

Video
https://youtu.be/kIUNslurQZ8