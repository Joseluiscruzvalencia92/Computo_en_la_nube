
//Librerias
#include <iostream>
#include <omp.h>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <filesystem>



#define N 1000
#define chunk 100

void imprimeArreglo(const float* d) {
    for (int i = 0; i < N; i++) {
        std::cout << "[" << d[i] << "] - ";
    }
    std::cout << std::endl;
}

//Función para leer un arreglo desde un txt

bool leerdatatxt(const  char* filename, float* arr) {

    std::ifstream file(filename);
    if (!file) {
        std::cout << "No se puede leer el archivo: " << filename << "\n";
        return false;
    }
    for (int i = 0; i < N; i++) { // Se comprueba que el archivo tenga los datos necesarios
        if (!(file >> arr[i])) {
            std::cout << "El archivo esta vacio o no tiene suficientes datos. \n";
            return false;
        }
    }
    file.close();
    return true;
}

int main()
{   
    srand((unsigned)time(NULL));  // semilla para valores random
    int opcion;
    float a[N], b[N], c[N];

do{
    std::cout << "===========================================\n";
    std::cout << " Programa para suma de arreglos en paralelo \n";
    std::cout << "===========================================\n";
    std::cout << "1. Llenar arreglos aleatoriamente\n";
    std::cout << "2. Llenar arreglos manualmente\n";
    std::cout << "3. Imprime areglos\n";
    std::cout << "4. Hacer suma y mostrar resultados\n";
    std::cout << "5. Salir\n";
    std::cout << "Seleccione una opcion: ";
     
    std::cin >> opcion;

    switch (opcion) {
    case 1: {
        int i;
        for (i = 0; i < N; i++)
        {
            a[i] = (float)rand() / RAND_MAX * 100.0f;
            b[i] = (float)rand() / RAND_MAX * 100.0f;
        }
        std::cout << "Arreglos llenados aleatoriamente.\n";
        std::cout << "\n\n\n\n";
        break;
    }
    case 2:
        //Cargar archivos txt con los datos manuales
        {
        std::cout << "Carpeta actual: " << std::filesystem::current_path() << "\n";
        if (leerdatatxt("A.txt", a) && leerdatatxt("B.txt", b)) {
            std::cout << "Archivos con datos cargados.\n";
        }
        else {
            std::cout << "Error al leer archivos txt.\n";
        }
        }

        break;
   
    case 3:{
        //Imprime los arreglos A y B
        int subop;
        std::cout << "\n1. Imprimir todo el arreglo\n";
        std::cout << "2. Imprimir 10 del inicio y 10 del final\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> subop;

        if (subop == 1) {
            std::cout << "\nArreglo A:\n";
            imprimeArreglo(a);
            std::cout << "\nArreglo B:\n";
            imprimeArreglo(b);
        }
        else if (subop == 2) {
            std::cout << "\nArreglo A (primeros 10):\n";
            for (int i = 0; i < 10; i++)
                std::cout << "[" << a[i] << "] - ";

            std::cout << "\nArreglo A (ultimos 10):\n";
            for (int i = N - 10; i < N; i++)
                std::cout << "[" << a[i] << "] - ";

            std::cout << "\n\nArreglo B (primeros 10):\n";
            for (int i = 0; i < 10; i++)
                std::cout << "[" << b[i] << "] - ";

            std::cout << "\nArreglo B (ultimos 10):\n";
            for (int i = N - 10; i < N; i++)
                std::cout << "[" << b[i] << "] - ";

            std::cout << "\n\n\n\n";
        }
        else {
            std::cout << "Opcion invalida.\n";
        }
        break;
    }
    case 4: {
        //Realiza la suma paralela
        int i;
        int pedazos = chunk;

        #pragma omp parallel for \
        shared(a, b, c, pedazos) private(i) \
        schedule(static, pedazos)

        for (i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
        }

        std::cout << "\nSuma realizada.\n";

        int subop;
        std::cout << "\n1. Imprimir todo el arreglo C\n";
        std::cout << "2. Imprimir 10 del inicio y 10 del final\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> subop;

        if (subop == 1) {
            std::cout << "\nArreglo C (A + B):\n";
            imprimeArreglo(c);
        }
        else if (subop == 2) {
            std::cout << "\nArreglo C (primeros 10):\n";
            for (int i = 0; i < 10; i++)
                std::cout << "[" << c[i] << "] - ";

            std::cout << "\nArreglo C (ultimos 10):\n";
            for (int i = N - 10; i < N; i++)
                std::cout << "[" << c[i] << "] - ";

            std::cout << "\n";
        }
        else {
            std::cout << "Opcion invalida.\n";
        }

        break;
    }
    case 5:
        std::cout << "\n";
        std::cout << "Adios!!!\n";
        break;

    default:
        std::cout << "\n";
        std::cout << "Opcion invalida!!!!!! Elija un numero de 1 al 5.\n";
        std::cout << "\n\n\n\n";
    }


} while (opcion != 5);

}
