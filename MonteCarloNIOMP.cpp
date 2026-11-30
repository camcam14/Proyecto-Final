#include <iostream>
#include <cmath>
#include <vector>
#include <random> 
#include <omp.h>

/**
 * @brief Evalúa la función que se va a integrar en cinco dimensiones
 *
 * @param varInd Es un vector que tiene las variables independientes 
 *
 * @return El resultado evaluado de la función que se va a integrar
 */

double funcInt(std::vector<double> varInd) {
  double sumaint = 0.0;
  std::vector<double> a = {1.0, 0.5,0.2,0.2,0.2};

  for(int i = 0; i < 5; ++i) {
    double sumaint2 = 0.0;
    for(int j = 0; j < 5; ++j) {
      if(j != i){
        sumaint2 += varInd[j];
      }
    }
    sumaint += 0.5 * a[i] * (varInd[i] * varInd[i]) * ( 2.0 + std::sin(sumaint2));
  }

  return std::exp(sumaint);
}

/**
 * @brief Implementa el método de Monte Carlo de punto medio para aproximar la integral multidimensional haciendo uso de paralelización con OMP.
 * 
 * @param limInf Es el límite inferior de la integral
 * @param limSup Es el límite superior de la integral
 * @param numale Es la cantidad de números pseudoaleatorios
 * @param func Es un puntero que apunta a la función en la que se definió lo que se va a integrar
 * @return Es el resultado de la aproximación de la integral
 */
  
double monteCarlo(double limInf, double limSup, int numale, double (*func)(std::vector<double>)) {

  double suma = 0.0;

double inicio = omp_get_wtime();

#pragma omp parallel reduction(+:suma) 
  {
  std::random_device rd;
  std::mt19937 mt(rd());
  std::uniform_real_distribution<double> dist(limInf, limSup);
  
  std::vector<double> varInd(5);

  #pragma omp for
  for (int i = 0; i < numale; ++i) {
    varInd[0] = dist(mt);
    varInd[1] = dist(mt);
    varInd[2] = dist(mt);
    varInd[3] = dist(mt);
    varInd[4] = dist(mt);

    double funcEvaluada = func(varInd);
 
    suma += funcEvaluada;
  }
} 
    double aproximación = ((limSup - limInf) * (limSup - limInf) * (limSup - limInf) * (limSup - limInf) * (limSup - limInf)) * (suma / numale);
    double final = omp_get_wtime();

    std::cout<< "El tiempo de ejecución es: " << final - inicio << "segundos" << std::endl;
    return aproximación;
  }

/**
 * @brief Llama a la función que implementa Monte Carlo de punto medio e imprime el resultado de la aproximación. Además, inicializa un región paralela en donde se dividirá el cálculo de la integral en varios hilos.
 * @param inicio Comienza a contar el tiempo de la ejecución de la región paralelizada
 * @param final Devuelve el tiempo final de la ejecución de la región paralelizada
 *
 * @return Devuelve 0 si funciona bien
 */
 
int main() {
  double resultado = monteCarlo(0.0, 1.0, 100000000, funcInt);
  
  std::cout << "El resultado de la integral es: " << resultado << std::endl;

  return 0;
}
