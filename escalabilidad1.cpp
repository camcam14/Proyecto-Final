#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <fstream>

/**
 * @brief Evalúa la función que se va a integrar en cinco dimensiones
 *
 * @param varInd Es un vector que tiene las variables independientes 
 *
 * @return El resultado evaluado de la función que se va a integrar
 */

double funcInt(const std::vector<double>& varInd) {
  double sumaint = 0.0;
  std::vector<double> a = {1.0, 0.5, 0.2, 0.2, 0.2};

  for(int i = 0; i < 5; ++i) {
    double sumaint2 = 0.0;
    for(int j = 0; j < 5; ++j) {
      if(j != i) {
        sumaint2 += varInd[j];
      }
    }
  sumaint += 0.5 * a[i] * (varInd[i] * varInd[i])* (2.0 + std::sin(sumaint2));
  }
  
  return std::exp(sumaint);
}

/**
 * @brief Implementa el método de Monte Carlo de punto medio para aproximar la integral multidimensional. Lo hace generando números pseudoaleatorios.
 *
 * @param limInf Es el límite inferior de la integral
 * @param limSup Es el límite superior de la integral
 * @param numale Es la cantidad de números pseudoaleatorios
 * @param func Es un puntero que apunta a la función en la que se definió lo que se va a integrar
 * @return Es el resultado de la aproximación de la integral
 */

double monteCarlo(double limInf, double limSup, long long numale, double (func)(const std::vector<double>&), std::mt19937& mt) {
  std::uniform_real_distribution<double> dist(limInf, limSup);
  double suma = 0.0;
  std::vector<double> varInd(5);

  for(long long i = 0; i < numale; ++i) {
    varInd[0] = dist(mt);
    varInd[1] = dist(mt);
    varInd[2] = dist(mt);
    varInd[3] = dist(mt);
    varInd[4] = dist(mt);

    double funcEvaluada = func(varInd);
    suma += funcEvaluada;
  }
    
  double aproximacion = ((limSup - limInf) * (limSup - limInf) * (limSup - limInf) * (limSup - limInf) * (limSup - limInf)) * (suma / numale);

    return aproximacion;
}

/**
 * @brief Llama a la función que implementa Monte Carlo de punto medio para distintas cantidades de números pseudaleatorios (N), calcula el error relativo respecto al valor de referencia y guarda los resultados en un archivo csv.
 *
 * @return Devuelve 0 si funciona bien
 */

int main() {
  double referencia = 2.923651;
  std::vector<long long> N = {100, 1000, 10000, 100000, 1000000, 10000000};
  std::mt19937 mt(12345);
  std::ofstream archivo("resultados.csv");
  
  archivo << "N,Integral,Error\n";

  for(int i = 0; i < N.size(); ++i) {
    double resultado = monteCarlo(0.0, 1.0, N[i], funcInt, mt);
    double error = std::abs(resultado - referencia) / referencia;
    
    std::cout << "N: " << N[i]  << " Integral: " << resultado << " Error: " << error  << std::endl;
    
    archivo << N[i] << ","  << resultado << "," << error << "\n";
  }
  
  archivo.close();

  return 0;
}
