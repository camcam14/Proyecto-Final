#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <mpi.h>

/**
 * @brief Evalúa la función que se va a integrar en cinco dimensiones
 *
 * @param varInd Es un vector que tiene las variables independientes 
 *
 * @return El resultado evaluado de la función que se va a integrar
 */

double funcInt(std::vector<double> varInd) {
  double sumaint = 0.0;
  std::vector<double> a = {1.0, 0.5, 0.2, 0.2, 0.2};

  for(int i = 0; i < 5; ++i) {
    double sumaint2 = 0.0;
    for(int j = 0; j < 5; ++j) {
      if(j != i) {
        sumaint2 += varInd[j];
      }
    }
    sumaint += 0.5 * a[i] * (varInd[i] * varInd[i]) * (2.0 + std::sin(sumaint2));
  }

  return std::exp(sumaint);
}

/**
 * @brief Implementa el método de Monte Carlo de punto medio para aproximar la integral multidimensional mediante el uso de paralelización con MPI. Distribuye las muestras entre los procesos disponibles, realiza las evaluaciones locales y combina los resultados parciales para obtener la aproximación final de la integral.
 *
 * @param limInf Es el límite inferior de la integral
 * @param limSup Es el límite superior de la integral
 * @param numale Es la cantidad de números pseudoaleatorios
 * @param func Es un puntero que apunta a la función en la que se definió lo que se va a integrar
 * @param rank Es el identificador del proceso actual
 * size es la cantidad total de procesos disponibles
 * @return Es el resultado de la aproximación de la integral
 */


double monteCarlo(double limInf, double limSup, int numale,
                 double (*func)(std::vector<double>), int rank, int size) {

  double suma = 0.0;
  int numaleLocal = numale / size;

  if(rank < numale % size) {
    numaleLocal++;
  }

  std::random_device rd;
  std::mt19937 mt(rd() + rank);
  std::uniform_real_distribution<double> dist(limInf, limSup);

  std::vector<double> varInd(5);

  MPI_Barrier(MPI_COMM_WORLD);
  double inicio = MPI_Wtime();

  for(int i = 0; i < numaleLocal; ++i) {
    varInd[0] = dist(mt);
    varInd[1] = dist(mt);
    varInd[2] = dist(mt);
    varInd[3] = dist(mt);
    varInd[4] = dist(mt);

    double funcEvaluada = func(varInd);

    suma += funcEvaluada;
  }

  double sumaTotal = 0.0;

  MPI_Reduce(&suma, &sumaTotal, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

  double final = MPI_Wtime();
  double tiempoLocal = final - inicio;
  double tiempoTotal = 0.0;

  MPI_Reduce(&tiempoLocal, &tiempoTotal, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

  double aproximacion = (limSup - limInf) * (limSup - limInf) *
                        (limSup - limInf) * (limSup - limInf) *
                        (limSup - limInf) * (sumaTotal / numale);

  if(rank == 0) {
    std::cout << "El resultado de la integral es: " << aproximacion << std::endl;
    std::cout << "Numero de procesos: " << size << std::endl;
    std::cout << "Tiempo de ejecucion: " << tiempoTotal << " segundos" << std::endl;
  }

  return aproximacion;
}

/**
 * @brief Función principal del programa que nicializa el entorno MPI. Obtiene el identificador y la cantidad de procesos, ejecuta el método de Monte Carlo y finaliza el entorno MPI.
 *
 * @param argc Cantidad de argumentos recibidos por el programa
 * @param argv Arreglo de argumentos recibidos por el programa
 *
 * @return Devuelve 0 si el programa finaliza correctamente
 */


int main(int argc, char* argv[]) {

  MPI_Init(&argc, &argv);

  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  double resultado = monteCarlo(0.0, 1.0, 100000, funcInt, rank, size);

  MPI_Finalize();

  return 0;
}
