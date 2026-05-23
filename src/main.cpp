#include "raylib.h"
#include "lib.h"
#include <cmath>
#include <iostream>
#include <vector>

double t = 0; // contador de tiempo
double v = 0.5; // velocidad de propagación, la simulación puede explotar si aumentas mucho este valor
double dt; // paso de tiempo
double frecuencia = 10.0; // frecuencia de la onda
int thickness = 20; // grosor de la "esponja" es para que parezca que la onda se va más allá de los bordes, igualar esto a 0 hará que choque con todos los bordes

double scale = 50; // 50 píxeles por unidad esto no está bien implementado por ahora, no mover
double xmin = -6, xmax = 6, ymin = -2.25*3/2, ymax = 2.25*3/2;  // extremos del dominio de la funcion a(x, y, t)

int resX = (int)(scale * (xmax - xmin)); // en un inicio la resolucion iba a ser modificable, como esto afectaba el rendimiento es mejor dejarla calculada con esto
int resY = (int)(scale * (ymax - ymin)); 

double dx = (xmax - xmin) / resX; // estamos usando distancias finitas para calcular el laplaciano de a
double dy = (ymax - ymin) / resY;

auto xDomain = getArrayInterval(xmin, xmax, resX); // dominio de a
auto yDomain = getArrayInterval(ymin, ymax, resY); // a: xDomain x yDomain -> R

double wallx = -2; // posicion x de la pared
double yMaxRendija = 3; // extremos superiores e inferiores de la rendija, en el renderizado estos valores son multiplicados por 100
double yMinRendija = 2.8;

double f (double x) { // una funcion de prueba, se puede graficar con Graph(f, scale, xmin, xmax, resolucion, color);
    return std::pow(cosf(PI*x/2), 2);
}

double a0 (double x, double y) { // esta funcion genera un pulso esférico que se puede usar como condicion inicial
    double centerX = -4.0; 
    double dx = x - centerX;
    double dy = y;
    double dist = sqrt(dx*dx + dy*dy);
    
    if (dist <= 0.5 && x!= -4) {
        return 2 * f(dist);
    } else return 0;
}

double getSponge(int i, int j, int resX, int resY, int thickness) { 
    // funcion "esponja", su objetivo es absorver la energia del sistema en los bordes
    // está configurada para que solo absorba despues de atravesar la rendija
    

    // Solo actuar de la mitad de la pantalla (wallx) en adelante
    if (xDomain[i] < wallx) return 0.0;

    int d_top = j;                               // Distancia al borde superior
    int d_bottom = (resY - 1) - j;               // Distancia al borde inferior
    int d_right = (resX - 1) - i;                // Distancia al borde derecho

    // Buscamos la distancia mínima a cualquiera de esos tres bordes
    int minDist = thickness + 1;
    if (d_top < thickness) minDist = d_top;
    if (d_bottom < thickness && d_bottom < minDist) minDist = d_bottom;
    if (d_right < thickness && d_right < minDist) minDist = d_right;

    if (minDist < thickness) {
        // La intensidad crece a medida que nos acercamos al borde (distancia disminuye)
        double norm = (double)(thickness - minDist) / thickness;
        return 0.4 * (norm * norm); 
    }
    return 0.0;
}

int main() {
    InitWindow(screenWidth, screenHeight, "Ondas");
    //TakeScreenshot(const char *fileName); por implementar, sacar screenshots
    SetTargetFPS(60);
    
    // configuración de camara, todo default pues estamos en 2D
    Camera2D cam = {0};
    cam.target = {0, 0};      
    cam.offset = {screenWidth/2, screenHeight/2};  
    cam.rotation = 0.0f;
    cam.zoom = 1.0f; 

    // matrices de a, en vez de usar una funcion como tal, guardamos la imagen de esta funcion en una matriz que vamos actualizando conforme pasa el tiempo
    std::vector<std::vector<double>> pre_a(resY, std::vector<double>(resX, 0.0));
    std::vector<std::vector<double>> a(resY, std::vector<double>(resX, 0.0));
    std::vector<std::vector<double>> post_a(resY, std::vector<double>(resX, 0.0));

    // Crear textura y buffer de píxeles
    // la funcion plot grafica el estado de la onda con un mapa de color y esto lo renderizamos como buffer de pixeles
    Image img = GenImageColor(resX, resY, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    std::vector<Color> pixels(resX * resY);

    
    // --- SEGURIDAD CFL ---
    // El paso de tiempo matemático máximo permitido para que no explote la simulación
    double dt_estable = 0.5 * (1.0 / v) / sqrt(1.0/(dx*dx) + 1.0/(dy*dy));
    double acumulador_tiempo = 0.0;
    // por investigar: CFL y metodos numéricos

    pre_a = a; // esto es necesario para poder calcular post_a

    while (!WindowShouldClose()) { // bucle infinito hasta cerrar la ventana
        
        dt = GetFrameTime(); // obtenemos el tiempo desde el ultimo frame

        if (dt > 0.1) dt = 0.1; // limitamos el paso de tiempo a 0.1


        acumulador_tiempo += dt;  // si el tiempo acumulado es mayor que el dt estable, ejecutamos varios pasos antes de mostrar el siguiente frame
        while (acumulador_tiempo > dt_estable) { // asi evitando perder frames en caso de que se tarde mucho en calcular un paso de tiempo
            t += dt_estable; // aumentamos el contador de tiempo
            post_a = a;

            // este trozo de codigo fixea la onda antes de la rendija a una onda plana fija
            for (int j = 0; j < resY; j++) {
                for (int i = 0; i< resX; i++) {
                    if (-4 + v*t < wallx) { // -4 + v*t es la posicion de la onda plana antes de llegar a la rendija
                        if (xDomain[i] <= -4 + v*t)
                            a[j][i] = sin(frecuencia/v *xDomain[i] - frecuencia * t); // la fase espacial es k = omega/v
                    } else {
                        if (xDomain[i] < wallx-0.01) // cuando la onda plana alcance la rendija hacemos que los valores fijos sean hasta un poco antes de esta
                        a[j][i] = sin(frecuencia/v *xDomain[i] - frecuencia * t); // para que el espacio entre rendijas se actualicen normalmente
                    }
                }
            }

            // recorremos la matriz de a para actualizar su estado
            for (int j = 1; j < resY-1; j++) {
                for (int i = 1; i < resX-1; i++) {
                    if (xDomain[i]!= wallx) { // comprobamos que no estemos actualizando los valores que estan en la pared, estos deben estar fijos en 0
                        double d2a_dx2 = (a[j][i+1] + a[j][i-1] - 2*a[j][i] )/std::pow( dx, 2 ); // segundas derivadas espaciales por metodo de diferencias finitas
                        double d2a_dy2 = (a[j+1][i] + a[j-1][i] - 2*a[j][i] )/std::pow( dy, 2 );
                        double next_val = 2*a[j][i] - pre_a[j][i] + (v*v) * (dt_estable*dt_estable) * ( d2a_dx2 + d2a_dy2 ); // almacenamos temporalmente aqui el valor nuevo de la matriz a

                        double gamma = getSponge(i, j, resX, resY, thickness); // si estamos cerca de los bordes el valor de gamma será distinto de 0
                        post_a[j][i] = next_val - gamma * (a[j][i] - pre_a[j][i]); // introducimos un factor de amortiguacion, esta es la "esponja" absorbiendo la onda
                    } else if (abs(yDomain[j]) <= yMaxRendija && abs(yDomain[j]) >= yMinRendija) { // en caso de estar entremedio de las rendijas si debemos actualizar (trozo de codigo mejorable)
                        double d2a_dx2 = (a[j][i+1] + a[j][i-1] - 2*a[j][i] )/std::pow( dx, 2 );
                        double d2a_dy2 = (a[j+1][i] + a[j-1][i] - 2*a[j][i] )/std::pow( dy, 2 );double next_val = 2*a[j][i] - pre_a[j][i] + (v*v) * (dt_estable*dt_estable) * ( d2a_dx2 + d2a_dy2 );
                        double gamma = getSponge(i, j, resX, resY, thickness);
                        post_a[j][i] = next_val - gamma * (a[j][i] - pre_a[j][i]);
                    }   
                }
            }

            // después de calcular post_a rotamos los valores, el actual ahora es el pasado, el futuro ahora es el presente
            // o sea, avanzamos temporalmente
            pre_a = a; 
            a = post_a;
            acumulador_tiempo -= dt_estable; // como avanzamos temporalmente le bajamos al acumulador para saber si podemos pasar al siguiente frame o debemos calcular otro paso
        }
        
        std::cout << GetFPS() << std::endl; // imprime los fps de la simulación en pantalla, descomentable si quieres

        BeginDrawing(); // setup para empezar a graficar
            ClearBackground(BLACK);
            BeginMode2D(cam);

            // renderizado
            Plot(a, 2, -1, 1, resX, resY, tex, pixels); // ploteamos el valor actual de a
            DrawLineEx({100*(float)wallx, screenHeight},   {100*(float)wallx, 100*(float)yMaxRendija}, 2, WHITE);  // dibujamos las rendijas como lineas
            DrawLineEx({100*(float)wallx, -screenHeight}, {100*(float)wallx, -100*(float)yMaxRendija}, 2, WHITE);
            DrawLineEx({100*(float)wallx, -100*(float)yMinRendija},   {100*(float)wallx, 100*(float)yMinRendija}, 2, WHITE);
            // fin del renderizado

            EndMode2D();
        EndDrawing();
    } // lo que sigue se ejecuta al cerrar la ventana

    UnloadTexture(tex); // descargamos la textura antes de cerrar la ventana
    CloseWindow();

    return 0;
}