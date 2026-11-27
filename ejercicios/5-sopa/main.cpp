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

// Ejercicio 5 - Sopa de letras
// La letra, el formato de entrada y de salida estan en el README.md de esta carpeta.

bool esSolucion(int pos, int largo)
{
    return pos == largo;
}

bool esMovimientoValido(char **tablero, string palabra, int *movimientosx, int *movimientosy, int pos, int i, int x, int y, int f, int c)
{
    int proxX = x + movimientosx[i];
    int proxY = y + movimientosy[i];
    if (proxX >= f || proxX < 0)
    {
        return false;
    }
    if (proxY >= c || proxY < 0)
    {
        return false;
    }
    return tablero[proxX][proxY] == palabra[pos];
}

void hacerMov(int *movimientosx, int *movimientosy, int i, int &x, int &y)
{
    x += movimientosx[i];
    y += movimientosy[i];
}

void deshacerMov(int *movimientosx, int *movimientosy, int i, int &x, int &y)
{
    x -= movimientosx[i];
    y -= movimientosy[i];
}

bool hayCamino(char **tablero, string palabra, int pos, int *movimientosx, int *movimientosy, int &x, int &y, int largo, int f, int c)
{
    if (pos > largo)
    {
        return false;
    }
    if (esSolucion(pos, largo))
    {
        return true;
    }
    else
    {
        for (int i = 0; i < 4; i++)
        {
            if (esMovimientoValido(tablero, palabra, movimientosx, movimientosx, pos, i, x, y, f, c))
            {
                hacerMov(movimientosx, movimientosy, i, x, y);
                hayCamino(tablero, palabra, pos + 1, movimientosx, movimientosy, x, y, largo, f, c);
                deshacerMov(movimientosx, movimientosy, i, x, y);
            }
        }
    }
    return false;
}

int main()
{
    // Estas dos lineas son solo para optimizar: hacen que cin y cout sean mas
    // rapidos. No las borren. Con ellas, no mezclen cin/cout con scanf/printf.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cantProblemas;
    cin >> cantProblemas;
    for (int i = 0; i < cantProblemas; i++)
    {
        int f;
        int c;
        cin >> f >> c;
        char **tablero = new char *[f];
        for (int j = 0; j < f; j++)
        {
            tablero[j] = new char[c];
            for (int k = 0; k < c; k++)
            {
                cin >> tablero[f][c];
            }
        }
        string palabra;
        cin >> palabra;
        int *movimientosx = new int[4];
        int *movimientosy = new int[4];
        movimientosx[0] = 1;
        movimientosx[1] = -1;
        movimientosx[2] = 0;
        movimientosx[3] = 0;
        movimientosy[0] = 0;
        movimientosy[1] = 0;
        movimientosy[2] = 1;
        movimientosy[3] = -1;
        int largo = palabra.length();
        int x = -1;
        bool salir = true;
        for (int j = 0; j < f && salir; j++)
        {
            for (int k = 0; k < c && salir; k++)
            {
                if (tablero[j][k] == palabra[0])
                {
                    if (hayCamino(tablero, palabra, 1, movimientosx, movimientosy, j, k, largo, f, c))
                    {
                        cout << "SI" << '\n';
                        salir = false;
                    }
                }
            }
        }
        if (x == -1)
        {
            cout << "NO" << '\n';
        }
    }
    return 0;
}
