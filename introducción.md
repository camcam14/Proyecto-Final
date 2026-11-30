## Introducción

La integración mediante los métodos de Monte Carlo constituye un pilar de las técnicas de matemáticas aplicadas. La idea consiste en estimar el valor medio de una función utilizando números pseudoaleatorios y emplear esta estimación para aproximar una integral.

Considere:

\f[
I = \int_a^b f(x),dx.
\f]

El valor promedio o valor medio de la función \f$f\f$ se define mediante:

\f[
\langle f \rangle = \frac{1}{b-a}\int_a^b f(x),dx.
\f]

Por lo tanto:

\f[
I = \langle f \rangle (b-a).
\f]

La idea es estimar \f$\langle f \rangle\f$ usando \f$N\f$ números pseudoaleatorios, mediante la aproximación:

\f[
\langle f \rangle \approx \frac{1}{N}\sum_{i=1}^{N} f(x_i).
\f]

De esta manera:

\f[
I \approx \frac{b-a}{N}\sum_{i=1}^{N} f(x_i),
\f]

donde los \f$x_i\f$ son números pseudoaleatorios en el intervalo \f$[a,b]\f$. La técnica de Monte Carlo es particularmente poderosa para evaluar integrales en muchas dimensiones.

## Integral utilizada

Para implementar el método de integración de Monte Carlo se utiliza la siguiente integral de cinco dimensiones:

\f[
I = \int_{[0,1]^5}
\exp\left(
\sum_{i=1}^{5} 0.5a_i x_i^2
\left[
2+\sin\left(
\sum_{\substack{j=1,j\neq i}}^{5}x_j
\right)
\right]
\right)
\approx 2.923651.
\f]

Los coeficientes utilizados son:

\f[
a_i=(1,0.5,0.2,0.2,0.2).
\f]

La región de integración corresponde al hipercubo unitario de cinco dimensiones, definido por \f$[0,1]^5\f$.

## Análisis del error

Adicionalmente, se estudia la incertidumbre estadística de la aproximación mediante:

\f[
\sigma = V\sqrt{\frac{\operatorname{var}(f)}{N}},
\f]

donde (V) representa el volumen de la región de integración y la varianza de la función se define como:
\f[
\operatorname{var}(f)=\langle f^2\rangle-\langle f\rangle^2.
\f]

Para la integral utilizada, el volumen de la región es (V=1). El error estadístico del método de Monte Carlo decrece proporcionalmente a \f$N^{-1/2}\f$.

Se realizan gráficas para observar el comportamiento del error al aumentar el número de muestras y comparar los resultados obtenidos con el valor de referencia \f$2,923651\f$.

## Desarrollo del proyecto

El desarrollo del problema abarca los siguientes aspectos:

- Se emplea el método de Monte Carlo para evaluar una integral multidimensional.
- Se estudia el error como función del número de muestras (N) para comprobar su escalabilidad.
- Se implementa el paralelismo de memoria compartida mediante OpenMP para acelerar el procedimiento.
- Se implementa el paralelismo de memoria distribuida mediante MPI para acelerar el procedimiento.
- Se evalúa y compara la escalabilidad de cada implementación.
