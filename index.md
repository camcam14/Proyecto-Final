La integración con los métodos de Monte Carlo constituye un pilar de las técnicas de matemáticas aplicadas. 
La idea corresponde a estimar el valor medio de una función para estimar una integral usando números aleatorios. 

Considere:
\begin{equation}
    I = \int_{a}^{b} f(x)\,dx. \tag{5}
\end{equation}

El valor promedio o valor medio de la función $f$ lo define el análisis mediante
\begin{align}
    \langle f \rangle &= \frac{1}{b - a} \int_{a}^{b} f(x)\,dx \tag{6} \\
    \implies I &= \langle f \rangle (b - a). \tag{7}
\end{align}

La idea es estimar $\langle f \rangle$ usando $N$ números pseudoaleatorios, mediante la aproximación
\begin{equation}
    \langle f \rangle \approx \frac{1}{N} \sum_{i=1}^{N} f(x_i) \implies I \approx \frac{b - a}{N} \sum_{i=1}^{N} f(x_i), \tag{8}
\end{equation}
donde los $x_i$ son números pseudoaleatorios en el intervalo $[a, b]$. La técnica de Monte Carlo es particularmente poderosa para evaluar integrales en muchas dimensiones.

Para implementar el método de Monte Carlo del punto medio se va a utilizar la siguiente integral:

\int\limits_{[0,1]^5} \exp\left(\sum_{i=1}^{5} 0.5 a_i x_i^2 \left(2 + \sin \sum_{j=1, j \neq i}^{5} x_j\right)\right) \approx 2.923651

Con 

\quad a_i = (1, 0.5, 0.2, 0.2, 0.2)

La cual corresponde a una integral de cinco dimensiones, lo que quiere decir que se está integrando un hipercubo.
El desarrollo del problema abarca los siguientes aspectos:

- Se emplea la técnica de Monte Carlo de punto medio para evaluar una integral multidimensional. 
- Se estudia el error como función de N para comprobar la escalabilidad.
- Se utiliza el paralelismo de memoria compartida para acelerar el procedimiento.
- Se utiliza el paralelismo de memoria distribuida para acelerar el procedimiento.
- Se evalúa la escalabilidad en cada caso.




