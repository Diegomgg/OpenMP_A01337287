#include <iostream>
#include <cstdlib>
#include <ctime>
#include <omp.h>
#define N 10000
#define chunk 10
#define mostrar 10

using namespace std;

void imprimeArreglo(float *d);

int main() {
    std::cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N];
    
    srand((unsigned)time(0));

    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }

    omp_set_num_threads(7);

    #pragma omp parallel
    {
        #pragma omp single
        std::cout << "Numero de threads activos: " << omp_get_num_threads() << std::endl;
    }

    #pragma omp parallel for shared(a, b, c) schedule(static, chunk)
    for (int i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
        if (i % 1000 == 0) { // Imprime cada 1000 elementos
            int tid = omp_get_thread_num();
            #pragma omp critical
            std::cout << "Thread " << tid << " sumo el elemento " << i 
                      << ": " << a[i] << " + " << b[i] << " = " << c[i] << std::endl;
        }
    }
    
    // Impresión de los primeros valores (opcional)
    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a); // Impresión de los primeros valores (opcional)
    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);

    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo final: " << std::endl;
    imprimeArreglo(c);

    return 0;
}

void imprimeArreglo(float *d) {
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl;
}