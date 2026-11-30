## Metodología

Para realizar la implementación del Método de Monte Carlo de la integral de cinco dimensiones, se hizo lo siguiente:

## Implementación de Monte Carlo

1. Se establece el número de muestras aleatorias (N) y la dimensión del problema.
2. Se generan cinco coordenadas aleatorias independientes y uniformemente distribuidas en el intervalo ([0,1]).
3. Se evalúa la función en cada punto generado.
4. Se acumulan los valores obtenidos durante las (N) evaluaciones.
5. Se calcula el promedio de las evaluaciones y se multiplica por el volumen de la región de integración.
6. Se compara el resultado con el valor de referencia para analizar la precisión de la aproximación.

Para ello, se hizo un código en C++ que implementa Monte Carlo del punto medio mediante tres funciones: la función que calcula y evalúa lo que se va a integrar, una función para 
implementar Monte Carlo de punto medio y una que establece el los limites, el N e imprime el resultado.

## Memoria distribuida
Implementa el mismo código pero con los cambios necesarios para hacer el paralelismo. 

Ya que, MPI permite distribuir el cálculo entre varios procesos, que pueden ejecutarse en diferentes unidades de procesamiento. 
Cada proceso realiza una parte de las evaluaciones y posteriormente se combinan los resultados parciales mediante operaciones de comunicación colectiva.

## Memoria compartida
Implementa el mismo código pero con los cambios necesarios para hacer el paralelismo. 

Ya que, OpenMP permite distribuir el trabajo entre varios hilos de ejecución dentro de un sistema de memoria compartida. 
En esta implementación, las evaluaciones de la función se distribuyen entre los hilos, permitiendo realizar múltiples cálculos simultáneamente.
