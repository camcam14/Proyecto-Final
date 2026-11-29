#!/usr/bin/env python3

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
