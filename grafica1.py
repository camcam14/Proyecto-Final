#!/usr/bin/env python3

"""
@file grafica1.py
@brief Genera la gráfica del error de Monte Carlo en función de N. Para hacerlo lee el archivo csv y utiliza una escala logarítmica.
"""

import numpy as np
import matplotlib.pyplot as plt

datos = np.loadtxt("resultados.csv", delimiter=",", skiprows=1)

N = datos[:, 0]
errores = datos[:, 2]

plt.loglog(N, errores, 'o-', color='deeppink', label="Monte Carlo")

referencia = errores[0] * np.sqrt(N[0] / N)

plt.loglog(N, referencia, '--', color='mediumpurple', label=r"$N^{-1/2}$")

plt.xlabel("N")
plt.ylabel("Error relativo")
plt.title("Escalabilidad del método Monte Carlo")
plt.legend()
plt.show()
