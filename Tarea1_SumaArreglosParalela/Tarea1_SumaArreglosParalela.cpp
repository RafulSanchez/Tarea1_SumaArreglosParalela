// Tarea1_SumaArreglosParalela.cpp 
//
/* Proyecto: Suma de Arreglos en Paralelo
 * Objetivo: Implementar una solución de cómputo paralelo para resolver un problema numérico.
 */

#include <iostream>
#include <vector>

 // Esta inclusión es fundamental para que el compilador reconozca las directivas de OpenMP
 // configuradas previamente en las propiedades del proyecto.
#include <omp.h> 


#define N 1000 // Definimos el tamaño de los arreglos a 1000 elementos.
#define chunk 100 // Definimos pedazos de trabajo para repartir entre los hilos.
#define mostrar 15 // Cantidad de datos para la visualización.

void imprimirArreglo(float* d);

int main()
{
    std::cout << "Sumando Arreglos en Paralelo con OpenMP!\n";
    float a[N], b[N], r[N];
    int i, opcion;
    float multA = 12.0, multB = 8.1; // Establecemos valores iniciales por defecto.

    // Se solicita al usuario cómo desea llenar los datos de los arreglos.
    // Por Default o Personalizado
    std::cout << "Seleccione una opcion de llenado:\n";
    std::cout << "1. Usar valores predefinidos (A=i*12, B=i*8.1)\n";
    std::cout << "2. Ingresar multiplicadores personalizados manualmente\n";
    std::cout << "Opcion: ";
    std::cin >> opcion;

    if (opcion == 2) {
        std::cout << "Ingrese multiplicador para Arreglo A: ";
        std::cin >> multA;
        std::cout << "Ingrese multiplicador para Arreglo B: ";
        std::cin >> multB;
    }

    // Proceso de generación y llenado de los arreglos de entrada.
    for (i = 0; i < N; i++) {
        a[i] = i * multA;
        b[i] = i * multB;
    }

    /* * PARALELISMO.
     * Utilizamos la directiva 'parallel for' para repartir la carga de la suma entre los núcleos del CPU.
     * 'shared' permite que todos los hilos lean A y B, y escriban en R.
     * 'private(i)' asegura que cada hilo tenga su propio contador de ciclo.
     */
#pragma omp parallel for \
    shared(a, b, r) private(i) \
    schedule(static, chunk)
    for (i = 0; i < N; i++) {
        r[i] = a[i] + b[i];
    }

    // Desplegamos elementos.
    std::cout << "\nResultados de la operacion tras el procesamiento paralelo:\n";
    std::cout << "Muestra del Arreglo A: " << std::endl;
    imprimirArreglo(a);
    std::cout << "Muestra del Arreglo B: " << std::endl;
    imprimirArreglo(b);
    std::cout << "Resultado final de la suma (Arreglo R): " << std::endl;
    imprimirArreglo(r);

    return 0;
}

// Función auxiliar para imprimir una parte de los arreglos y confirmar la funcionalidad.
void imprimirArreglo(float* d) {
    for (int x = 0; x < mostrar; x++) {
        std::cout << d[x] << " - ";
    }
    std::cout << std::endl;
}

