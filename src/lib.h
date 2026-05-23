#ifndef LIB_H
#define LIB_H
#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <vector>

const int screenWidth = 800*3/2; // tamaño de la ventana, si, no sé por qué está aqupi pero mejor no moverlo porque así funciona
const int screenHeight = 450*3/2;

void Line3D(Vector3 start, Vector3 end, double radius, Color col);

std::vector<double> getArrayInterval(double start, double end, int slices);

void Graph(double (*func)(double), double scale, double xStart, double xEnd, int resolution, Color col);
void Plot(std::vector<std::vector<double>> mat, double scale,
          double zMin, double zMax,
          int resolutionX, int resolutionY,
          Texture2D& tex, std::vector<Color>& pixels);

void envSetup();
Color PlasmaColor(float v, float vmin, float vmax);

#endif