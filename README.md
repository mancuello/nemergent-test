# Nemergent test – Generador concurrente de números

Programa en C que lanza N hilos; cada hilo genera M números aleatorios
(positivos y negativos) y los inserta en una de dos listas compartidas
según su signo. Al terminar, ambas listas se ordenan de forma ascendente
y se imprimen.

## Compilación y uso

    make
    ./program <threads> <numbers_per_thread>

Ejemplo: `./program 4 10` → 4 hilos, 10 números cada uno (40 en total).

## Diseño

- **Sincronización:** un mutex por lista (`pos_lock`, `neg_lock`), de modo
  que dos hilos solo compiten si insertan en la misma lista.
- **Ciclo de vida:** los `t_worker` se inicializan completamente antes de
  `pthread_create`; los mutex se destruyen después de `pthread_join`.
- **Ordenamiento:** se hace con `qsort` una sola vez, después de los joins
- **Validación de argumentos:** `strtol` en base 10 con chequeo de
  caracteres sobrantes, `ERANGE` y rango `int`. Hilos: 1..MAX_THREADS;
  números por hilo: > 0.
- **El 0** se considera positivo y va a `pos_list`.

## Verificación

- Valgrind Memcheck: sin errores ni leaks.
- Valgrind Helgrind / DRD: sin data races.
- ThreadSanitizer (`make re CC="cc -fsanitize=thread"`): sin warnings.

## Posibles mejoras con ayuda de la IA

1. **Mejora en la generacion de numeros random:** `rand()` usa un estado global protegido por un lock interno de glibc, por lo
que los hilos se serializan en cada llamada; además POSIX no garantiza que sea thread-safe y las ejecuciones no son reproducibles. `rand_r()` con una semilla distinta por hilo elimina la contención, pero su estado es de 32 bits (ciclo corto, baja calidad) y POSIX lo marca como obsoleto. La mejor opción
es un generador de 64 bits por hilo (por ejemplo splitmix64): sin lock, reproducible a partir de una semilla y cubriendo todo el rango de `int`, negativos incluidos, con una sola llamada por número.
2. **Reducir la contencion entre hilos:** Actualmente los hilos se ejecutan de manera paralela pero se pasan la mayor parte del tiempo esperando, un lock por lista, un lock por `rand()`, todo esto por cada iteracion de qty_numbers. La mejora seria que cada hilo almacene sus numeros en arrays locales y los agregue a las listas compartidas una sola vez al terminar haciendo uso unicamente de dos mutexes(para lista positiva y lista negativa) por hilo, mejorando el rendimiento.
3. **Evitar un `realloc` por cada insercion:** Hoy el programa usa reserva de memoria con cada insercion en cada lista. Copiando la lista completa al nuevo destino. Esto con una lista muy grande nos traeria problemas de rendimiento. Además lo hace con el mutex activado, por lo que los demas hilos esperan. Lo solucionamos reservando la memoria de entrada ya que es un dato conocido. `qty_numbers * threads`.
4. **Ordenamiento paralelo:** Hoy `qsort`ordena cada lista en un unico hilo. Con buffers locales, cada hilo podria ordenar sus numeros en paralelo, optimizando tiempo y luego agregarlos a la lista compartida con un merge sort. Y dato extra podemos eliminar duplicados si fuera el caso y aumentariamos el rendimiento ya que `qsort`cuesta 0(n log n), comparado con merge sort que cuesta: 0(n log k) con k = hilos.