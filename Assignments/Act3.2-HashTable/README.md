# Actividad: Diseño de dos Hash Tables (Encadenamiento y Sondeo Lineal)

Implementación en C++ de dos tablas hash (`TablaEncadenamiento` y `TablaSondeoLineal`) para guardar las 28 matrículas de `Students.csv`, probando altas, bajas con y sin lápidas, estadísticas y `rehash`.

## Instrucciones para compilar y ejecutar

Desde la carpeta de la actividad en `Assignments/` (donde está `Students.csv`):

```bash
g++ -std=c++17 main.cpp -o hashtables

.\hashtables.exe

Uso de IA:
La mayor parte de la lógica principal de las tablas hash (`TablaEncadenamiento` y `TablaSondeoLineal`, inserciones, búsquedas, manejo de lápidas y `rehash`) la desarrollé yo. Donde más utilicé IA (Gemini) fue en:
    **Generación de `Students.csv`:** Como el archivo original no estaba disponible, me generó un `.csv` de prueba con 28 matrículas válidas que incluían los casos específicos pedidos en los pasos de bajas, búsquedas y altas.
    Código para los archivos de salida: Me generó la estructura de manejo de archivos (`ofstream` y las funciones auxiliares en `main.cpp`) para guardar automáticamente la salida de cada paso tanto en consola como en `encadenamiento.out` y `sondeo.out`.
    Debugging: Lo usé para encontrar y corregir errores en las pruebas y casos borde (como el conteo exacto de sondeos/comparaciones, el cálculo circular del bloque más largo y la lectura limpia del `.csv`).
    Además, lo ocupé para formatear este archivo de README.md


Predicciones
    Paso 1 (m = 31, peor promedio de búsqueda): Va a ser peor sondeo lineal. Con 28 datos en 31 espacios (alpha es approx 0.90), las colisiones se pegan y forman bloques largos, obligando a revisar casillas de otras matrículas. En encadenamiento cada lista solo guarda las que cayeron en ese mismo índice. (Resultado: 2.14 sondeos vs 1.68 comparaciones).
    Paso 3 (¿cuántas fallan sin lápidas?): De las inscritas van a fallar 3 (A00846007, A00844457 y A00845422), porque quedaron justo después de las bajas en [17] y [21], y al dejarlas VACIA se corta la búsqueda. (A01287161 tampoco sale porque sí se dio de baja).
    Polinomial base 31 con m = 31: Esperaba que repartiera mejor por usar toda la cadena, pero le fue pésimo: dejó 21 casillas vacías en encadenamiento y un bloque de 28 en sondeo. Como la base es 31 y m = 31, en (h * 31 + c) % 31 todo lo anterior se vuelve 0 mod 31 y el índice termina dependiendo solo del último dígito ('0'–'9'), usando solo 10 casillas. Con m = 67 ya no son múltiplos y sí dispersa bien.


Función hash propia y tabla comparativa
    Como las matrículas comparten prefijos parecidos (008, 012, 016, 017), tomé el número sin la 'A' y apliqué multiplicación de Knuth (num * 2654435761) + xorshift (h ^= h >> 16) antes del % m. Así se mezclan todos los dígitos y bajan las colisiones.

| Función | m | Vacías (Enc / Son) | Lista más larga | Bloque más largo |
| :--- | :---: | :---: | :---: | :---: |
| `h(k) = número mod m` | 31 | 14 / 3 | 5 | 25 |
| `h(k) = número mod m` | 67 | 46 / 39 | 2 | 9 |
| Polinomial base 31 (con la A) | 31 | 21 / 3 | 5 | 28 |
| Polinomial base 31 (con la A) | 67 | 43 / 39 | 2 | 5 |
| La tuya (Knuth + xorshift) | 31 | 12 / 3 | 3 | 24 |
| La tuya (Knuth + xorshift) | 67 | 46 / 39 | 3 | 4 |

    (Paso 5 vs Paso 1: con el mismo n = 28, encadenamiento mantuvo su promedio en 1.68, mientras sondeo lineal subió de 2.14 a 2.25 por la lápida que quedó sin reutilizar y un bloque máximo de 29).


preguntas:
¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?
    En sondeo lineal, una casilla VACIA es la señal que le indica a buscar que ahí se acabó la cadena de colisiones y que el alumno no está en la tabla. En el Paso 3 sin lápidas fallaron 3 alumnos que sí estaban inscritos (A00846007, A00844457 y A00845422): por ejemplo, A00846007 tiene h=17 y estaba guardada en [18], pero como dimos de baja A01287044 en [17] y la dejamos VACIA, al buscar A00846007 el programa revisa [17], la ve VACIA y se rinde en el primer sondeo. En encadenamiento no pasa porque cada casilla tiene su propia lista ligada; al eliminar un nodo de la lista en [17], simplemente se reenlazan los punteros y A00846007 y A00844457 siguen ahí sin romperse la cadena.

En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?
    Buscar A01287161 (h=10) costó 20 sondeos porque la casilla [10] quedó marcada como BORRADA. Como buscar no puede detenerse en una lápida (porque el elemento podría haberse guardado más adelante tras colisionar), tuvo que avanzar revisando casilla por casilla desde [10] hasta topar con [29] que sí estaba VACIA. Si hubiera cientos de altas y bajas sin hacer rehash, casi toda la tabla quedaría llena de lápidas (BORRADA) y casi no habría casillas VACIA; entonces tanto las búsquedas exitosas como las fallidas tendrían que recorrer prácticamente todo el arreglo ($O(m)$), degradando por completo el rendimiento.

¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?
    A00846007 tiene h=17 y ya estaba guardada en [18], mientras que la casilla [17] tenía una lápida (BORRADA) por la baja de A01287044. Si insertar hubiera metido A00846007 en la primera lápida que encontró ([17]) sin seguir buscando hasta una VACIA, habría insertado una segunda copia de A00846007 (quedaría tanto en [17] como en [18]), violando la regla de rechazar matrículas repetidas.

Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?
    Con alpha = 28/31 (approx 0.903), se degrada mucho más sondeo lineal. En los resultados se ve que formó bloques contiguos de hasta 25 casillas (y 29 en el Paso 5) porque los grupos que colisionan se van juntando unos con otros (agrupamiento primario), elevando el promedio a 2.14–2.25 sondeos (y hasta 20 en una búsqueda sin éxito). Encadenamiento aguanta mucho mejor ese alpha porque cada lista es independiente y promedió 1.68 comparaciones. Al hacer rehash a m = 67, el factor de carga baja a alpha = 28/67 (approx 0.418), se limpian todas las lápidas (0 borradas), el bloque máximo cae de 29 a 6 y los promedios bajan a 1.29 (encadenamiento) y 1.32 (sondeo lineal), quedando casi en O(1).

¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.
    Una buena función hash aprovecha todos los dígitos de la matrícula —en especial los últimos, que son los que más cambian entre alumnos— y evita que la base del cálculo sea múltiplo del tamaño m de la tabla. En mi tabla comparativa se nota claro: la polinomial base 31 con m = 31 es mala porque 31 % 31 == 0 anula toda la matrícula excepto el último dígito, dejando 21 casillas vacías en encadenamiento y un bloque de 28 casillas en sondeo lineal. En cambio, número mod m y mi función (Knuth + xorshift) sí aprovechan todo el número: con m = 31, mi función bajó la lista más larga de 5 a 3 y dejó menos casillas vacías (12 vs 14), y con m = 67 redujo el bloque máximo de sondeo lineal de 9 a 4.