#include <cassert>
#include <string>
#include <iostream>
#include <limits>
// Estructuras disponibles (descomentar las que se usen):
// #include "../../adts/ListImp.cpp"
// #include "../../adts/QueueImp.cpp"
// #include "../../adts/StackImp.cpp"
// #include "../../adts/MinHeap.cpp"
// #include "../../helpers/MergeSort.cpp"
using namespace std;

// Ejercicio 2 - Ranking desordenado
// La letra, el formato de entrada y de salida estan en el README.md de esta carpeta.

long long contarInversiones(int *llegando, int inicio, int final) {

    if (inicio >= final) {
        return 0;
    }

    int mitad = inicio + (final - inicio) / 2;
    long long izq = contarInversiones(llegando, inicio, mitad);
    long long der = contarInversiones(llegando, mitad + 1, final);
    long long cruzadas = 0;
    int j = mitad + 1;

    for (int i = inicio; i <= mitad; i++) {
        while (j <= final && llegando[i] > llegando[j]) {
            j++;
        }
        cruzadas += j - (mitad + 1);
    }

    int *aux = new int[final - inicio + 1];
    int i = inicio;
    j = mitad + 1;
    int k = 0;

    while (i <= mitad && j <= final) {
        if (llegando[i] <= llegando[j]) {
            aux[k++] = llegando[i++];
        }
        else {
            aux[k++] = llegando[j++];
        }
    }

    while (i <= mitad) {
        aux[k++] = llegando[i++];
    }

    while (j <= final) {
        aux[k++] = llegando[j++];
    }

    for (int i = 0; i < k; i++) {
        llegando[inicio + i] = aux[i];
    }
    delete[] aux;
    return izq + der + cruzadas;
}

int main()
{
    // Estas dos lineas son solo para optimizar: hacen que cin y cout sean mas
    // rapidos. No las borren. Con ellas, no mezclen cin/cout con scanf/printf.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cantProblemas;
    cin >> cantProblemas;

    for (int i = 0; i < cantProblemas; i++) {
        int largo;
        cin >> largo;
        int* ranking = new int[largo];
        for (int j = 0; j < largo; j++) {
            cin >> ranking[j];
        }
        cout << contarInversiones(ranking, 0, largo - 1) << '\n';
        delete[] ranking;
    }
    return 0;
}
