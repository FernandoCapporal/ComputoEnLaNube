#include <iostream>
#include <omp.h>
#include <random>

int N;
int chunk;
#define mostrar 10

void imprimeArreglo(float *d);

int main(int argc, char* argv[]) {

    if (argc < 3) {
        std::cerr << "Uso: " << argv[0] << " N chunk\n";
        return 1;
    }

    srand(time(nullptr));
    std::cout << "Sumando Arreglos en Paralelo!\n";

    int N = std::atoi(argv[1]);
    int chunk = std::atoi(argv[2]);
    std::vector<float> a(N), b(N), c(N);
    int i;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);


    for (i = 0; i < N; i++)
    {
        a[i] = dist(gen);
        b[i] = dist(gen);
    }
    int pedazos = chunk;

    double t_inicio, t_fin;

    t_inicio = omp_get_wtime();

    #pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }
    t_fin = omp_get_wtime();

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a.data());
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b.data());
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c.data());

    std::cout << " ";
    std::cout << "Tiempo de ejecucion (paralelo): " << (t_fin - t_inicio) << " segundos\n";
}

void imprimeArreglo(float *d)
{
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " _ ";
    std::cout << std::endl;
}
