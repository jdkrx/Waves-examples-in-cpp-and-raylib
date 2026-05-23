# Ejemplos de ondas en c++ y Raylib
Este repositorio es un intento de similación de ondas a partir de la ecuación de onda, a continuación hay un intento de explicación del método utilizado para esto desde una perspectiva amateur y poco profesional del tema, después de todo es un proyecto recreativo.
## Modelo matemático
El modelo consiste en tomar la ecuación
$$\frac{\partial^2 u(x,y,t)}{\partial t^2} = c^2 \nabla^2u(x,y,t).$$
y tomar la imagen de $u$ como una matriz $A_{ij}(t)$ con $A_{ij}(t) = u(X_i, Y_j, t)$ donde $X_i$ e $Y_j$ son listas de valores uniformemente espaciados con segmentos $\Delta x$ y $\Delta y$.
<!--\frac{A_{ij}(t+\Delta t) - 2A_{ij}(t) + A_{ij}(t - \Delta t)}{\Delta t^2} = c^2\left[\frac{}{}\right]-->
Usando el método de diferencias finitas en la ecuación de ondas hacemos las siguientes aproximaciones finitas
$$ 
    \frac{\partial^2u(x,y,t)}{\partial t^2} \to \frac{A_{i,j}(t+\Delta t) - 2A_{i,j}(t) + A_{i,j}(t - \Delta t)}{\Delta t^2}\\
    \frac{\partial^2u(x,y, t)}{\partial x^2} \to \frac{A_{i+1,j}(t) - 2A_{i,j}(t) + A_{i-1,j}(t)}{\Delta x^2}\\
    \frac{\partial^2u(x,y, t)}{\partial y^2} \to \frac{A_{i,j+1}(t) - 2A_{i,j}(t) + A_{i,j-1}(t)}{\Delta y^2}
$$
Para simplificar usaremos la siguiente notación
$$
    A^+_{i,j} = A_{i,j}(t+\Delta t)\\
    A^-_{i,j} = A_{i,j}(t-\Delta t)\\
    A_{i,j} = A_{i,j}(t)
$$
entonces la ecuación de ondas queda
$$
    \frac{A^+_{ij} - 2A_{ij} + A^-_{ij}}{\Delta t^2} = c^2\left[ \frac{A_{i+1,j} - 2A_{i,j} + A_{i-1,j}}{\Delta x^2} + \frac{A_{i,j+1} - 2A_{i,j} + A_{i,j-1}}{\Delta y^2} \right]
$$
En la parte de programación, es de nuestro interés despejar $A^+_{ij}$ quedando
$$
    A^+_{ij} = 2A_{ij} - A^-_{ij} + c^2 \Delta t^2 \left[ \frac{A_{i+1,j} - 2A_{i,j} + A_{i-1,j}}{\Delta x^2} + \frac{A_{i,j+1} - 2A_{i,j} + A_{i,j-1}}{\Delta y^2} \right]
$$
Esto nos permite encontrar el próximo estado de la malla en función del estado actual y el estado anterior. 
## Problemáticas del modelo y soluciones
Uno podría pensar, que con esto ya se tiene todo lo importante para empezar a simular, pero durante el desarrollo aparecieron tres problemas principales: los bordes de la malla, la estabilidad numérica y el rendimiento gráfico. 

Cada uno se resolvió con técnicas simples pero efectivas:

### Decaimiento amortiguado  
En los bordes de la malla, la onda tendía a rebotar porque el algoritmo intentaba acceder a índices inexistentes. Para evitarlo, se aplicó un amortiguamiento progresivo: los valores cercanos al borde se multiplican por un factor menor que 1, haciendo que la onda “desaparezca” suavemente. Esto no es físicamente exacto, pero visualmente da la sensación de que la onda atraviesa el dominio y se expande indefinidamente.


### Constante de Courant y seguridad CFL  
Al usar pasos de tiempo demasiado grandes, la simulación se volvía inestable. La condición CFL establece un límite:
$$
    \Delta t \leq \frac{1}{v\sqrt{\Delta x^{-2} + \Delta y^{-2}}}
$$
donde $v$ es la velocidad de propagación y $Δx$, $Δy$ son los espaciamientos de la malla. En el código se calcula  ```dt_estable``` y se avanza la simulación en pasos seguros, garantizando que la onda no “salte” más de un espacio en la malla en una iteración.

### Función Plot  
Dibujar pixel por pixel era demasiado lento. La solución fue crear una textura ```(Texture2D)``` y un buffer de colores ```(std::vector<Color>)```. La función Plot actualizael buffer con los valores de la malla y luego se dibuja toda la textura en un solo update de GPU. Esto reduce el costo de renderizado y permite mantener fluida la animacion.

## Nota final

Este repositorio es más un experimento visual y recreativo que un trabajo científico. Si alguien quisiera llevarlo a un nivel más riguroso, este código puede ser el primer paso hacia simulaciones más potentes.