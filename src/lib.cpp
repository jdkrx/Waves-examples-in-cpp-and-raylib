#include "lib.h"
#include "raylib.h"

void Graph(double (*func)(double), double scale, double xStart, double xEnd, int resolution, Color col) { // esta funcion permite graficar una funcion de R -> R
    auto xDomain = getArrayInterval(xStart, xEnd, resolution);
    for (int i = 0; i < resolution; i++) {
        DrawLineEx({float(xDomain[i]*scale), -float(scale*func(xDomain[i]))}, {float(scale*xDomain[i+1]), -float(scale*func(xDomain[i+1]))}, 1, col);
    } // hacemos muchas lineas rellenando la función y mientras mas alta la resolución más líneas se tienen
}

std::vector<double> getArrayInterval(double start, double end, int slices) { // esta función genera un intervalo igualmente espaciado entre dos valores
    std::vector<double> ret(slices + 1);
    for (int i = 0; i <= slices; i++) {
        ret[i] = (1.0f - (double)i / slices) * start + (double)i / slices * end;
    }
    return ret;
}

void Plot(std::vector<std::vector<double>> mat, double scale, // la función plot es la que hace la magia para poder visualizar la función de la onda
          double zMin, double zMax,
          int resolutionX, int resolutionY,
          Texture2D& tex, std::vector<Color>& pixels) {

    // mat es la matriz que representa el estado de la onda

    // Rellenar buffer de píxeles
    for (int j = 0; j < resolutionY; j++) {
        for (int i = 0; i < resolutionX; i++) {
            pixels[j*resolutionX + i] = PlasmaColor(mat[j][i], zMin, zMax); // a cada pixel del buffer le asignamos un color según la función plasmacolor
        }
    }

    // Actualizar textura en GPU
    UpdateTexture(tex, pixels.data());

    Vector2 pos = {- (float)resolutionX * (float)scale / 2.0f, - (float)resolutionY * (float)scale / 2.0f}; // este vector está para centrar el dibujo
    DrawTextureEx(tex, pos, 0.0f, scale, WHITE);

}

void envSetup() { // esto se usó durante las primeras pruebas, dibuja los ejes x e y
    DrawLineEx({-screenWidth,0}, {screenWidth,0}, 1.5f, WHITE);
    DrawLineEx({0,-screenHeight}, {0,screenHeight}, 1.5f, WHITE);
}

// Mapa de color tipo Plasma, esto no se como funciona, pero le das un valor y un intervalo, y te devuelve un rango de colores tipo "plasma"
Color PlasmaColor(float v, float vmin, float vmax) {
    // seguro contra valores no numéricos (NaN o Infinitos)
    if (std::isnan(v) || std::isinf(v)) return BLACK;

    if (v < vmin) v = vmin;
    if (v > vmax) v = vmax;

    float t = (v - vmin) / (vmax - vmin); 

    Color palette[4] = {
        {13, 8, 135, 255},   
        {126, 3, 168, 255},  
        {241, 90, 41, 255},  
        {249, 248, 33, 255}  
    };

    float scaled = t * 3.0f;       
    int idx = (int)scaled;         
    
    if (idx < 0) idx = 0;
    if (idx > 2) idx = 2;          
    
    float localT = scaled - idx;   

    Color c1 = palette[idx];
    Color c2 = palette[idx + 1];

    return {
        (unsigned char)(c1.r + localT * (c2.r - c1.r)),
        (unsigned char)(c1.g + localT * (c2.g - c1.g)),
        (unsigned char)(c1.b + localT * (c2.b - c1.b)),
        255
    };
}

