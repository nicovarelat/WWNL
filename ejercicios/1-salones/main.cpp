#include <cassert>
#include <string>
#include <iostream>
#include <limits>
// Estructuras disponibles (descomentar las que se usen):
// #include "../../adts/ListImp.cpp"
// #include "../../adts/QueueImp.cpp"
// #include "../../adts/StackImp.cpp"
#include "../../adts/MinHeap.cpp"
#include "../../helpers/MergeSort.cpp"
using namespace std;

// Ejercicio 1 - Salones de Bedelia
// La letra, el formato de entrada y de salida estan en el README.md de esta carpeta.

struct tipo
{
    int num;
    bool queSoy;
    tipo()
    {
    }
};

int funcion(tipo a, tipo b)
{
    return a.num - b.num;
}

int main()
{
    // Estas dos lineas son solo para optimizar: hacen que cin y cout sean mas
    // rapidos. No las borren. Con ellas, no mezclen cin/cout con scanf/printf.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cantidadCasos = 0;
    cin >> cantidadCasos;

    for (int i = 0; i < cantidadCasos; i++)
    {
        int cursos;
        cin >> cursos;
        MinHeap<tipo> heap((2 * cursos), funcion);
        for (int i = 0; i < cursos; i++)
        {
            int comienzo;
            cin >> comienzo;
            tipo inicio;
            inicio.num = comienzo;
            inicio.queSoy = true;
            heap.insertar(inicio);
        }

        for (int i = 0; i < cursos; i++)
        {
            int comienzo;
            cin >> comienzo;
            tipo inicio;
            inicio.num = comienzo;
            inicio.queSoy = false;
            heap.insertar(inicio);
        }

        int cant = 0;
        int max = 0;
        while (!heap.estaVacio())
        {
            tipo saco = heap.tope();
            if (saco.queSoy)
            {
                cant++;
            }
            if (!saco.queSoy)
            {
                cant--;
            }
            if (cant > max)
            {
                max = cant;
            }
            heap.eliminarTope();
        }
        cout << max << '\n';
    }

    return 0;
}
