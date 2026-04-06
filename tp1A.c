#include <stdio.h>      // Permite usar funciones como printf (mostrar en pantalla) y scanf (leer datos).
#include <stdlib.h>     // Permite usar funciones como rand (números aleatorios).
#include <time.h>       // Permite usar time() para inicializar la aleatoriedad.
#include <string.h>     // Permite usar funciones para manejar texto (como copiar strings).

// Definimos constantes para no usar números "sueltos" en el código.
#define FILAS 5         // Cantidad de filas del tablero.
#define COLUMNAS 5      // Cantidad de columnas del tablero.
#define MAX_DISPAROS 10 // Cantidad máxima de disparos permitidos.

// ======================= PROTOTIPOS =======================
// Un prototipo es una "declaración" de función.
// Le dice al compilador: "esta función existe, más abajo la vas a encontrar".

void inicializarTablero(char tablero[FILAS][COLUMNAS]);
// void significa que la función NO devuelve ningún valor.
// char tablero[FILAS][COLUMNAS] significa:
// - "char" = tipo de dato carácter (una letra o símbolo)
// - tablero[][] = matriz (como una tabla de 5x5)
// - los corchetes [] indican posiciones (fila y columna)

void mostrarTablero(char tablero[FILAS][COLUMNAS], int disparos);
// int disparos es un número entero que indica cuántos disparos se hicieron.

void mostrarTableroFinal(char tablero[FILAS][COLUMNAS], int filaBarco, int colBarco, int hundido);
// filaBarco y colBarco indican dónde está el barco.
// hundido indica si el barco fue acertado (1) o no (0).

void generarBarco(int *filaBarco, int *colBarco);
// El * indica un PUNTERO.
// Un puntero permite modificar la variable original.
// O sea: la función puede cambiar directamente filaBarco y colBarco.

int disparar(char tablero[FILAS][COLUMNAS], int filaBarco, int colBarco, int *disparos);
// Esta función devuelve un int:
// 1 = acertó el barco
// 0 = falló

void limpiarBuffer(void);
// void entre paréntesis significa que la función no recibe parámetros.

// ======================= MAIN =======================

int main(void)
{
    char tablero[FILAS][COLUMNAS];
    // Creamos una matriz de caracteres (como una tabla).
    // Cada posición puede guardar '.', 'A' o 'B'.

    int filaBarco;   // Fila donde está el barco.
    int colBarco;    // Columna donde está el barco.

    int disparos = 0;   // Contador de disparos.
    int opcion;         // Opción del menú.
    int juegoIniciado = 0; // 0 = no empezó, 1 = empezó.
    int hundido = 0;       // 0 = no hundido, 1 = hundido.

    // Ranking en memoria (cache del programa)
    char mejorJugador[50] = ""; // String para guardar nombre.
    int mejorPuntaje = 9999;    // Número alto inicial.

    srand(time(NULL));
    // srand inicializa la aleatoriedad.
    // time(NULL) devuelve el tiempo actual, así cada ejecución es distinta.

    do
    {
        printf("\n=============================\n");
        printf("      BATALLA NAVAL\n");
        printf("=============================\n");

        // Mostrar ranking
        if (mejorPuntaje != 9999)
        {
            printf("Mejor jugador: %s - %d disparos\n", mejorJugador, mejorPuntaje);
        }
        else
        {
            printf("Mejor jugador: (sin datos)\n");
        }

        printf("\n1. Iniciar juego\n");
        printf("2. Mostrar tablero\n");
        printf("3. Disparar\n");
        printf("4. Salir\n");

        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
            case 1:
                inicializarTablero(tablero);
                generarBarco(&filaBarco, &colBarco);
                // & significa "dirección de memoria"
                // Le pasamos la dirección para que la función pueda modificarla.

                disparos = 0;
                hundido = 0;
                juegoIniciado = 1;

                printf("\nJuego iniciado.\n");
                break;

            case 2:
                if (!juegoIniciado)
                    printf("\nPrimero inicie el juego.\n");
                else
                    mostrarTablero(tablero, disparos);
                break;

            case 3:
                if (!juegoIniciado)
                {
                    printf("\nPrimero inicie el juego.\n");
                }
                else
                {
                    hundido = disparar(tablero, filaBarco, colBarco, &disparos);

                    if (hundido)
                    {
                        char nombre[50];

                        printf("\nGanaste en %d disparos.\n", disparos);

                        mostrarTableroFinal(tablero, filaBarco, colBarco, 1);

                        printf("Nombre: ");
                        limpiarBuffer();
                        fgets(nombre, 50, stdin);

                        nombre[strcspn(nombre, "\n")] = '\0';
                        // Elimina el salto de línea

                        if (disparos < mejorPuntaje)
                        {
                            mejorPuntaje = disparos;
                            strcpy(mejorJugador, nombre);
                        }
                    }
                }
                break;
        }

    } while (opcion != 4);

    return 0;
}

// ======================= FUNCIONES =======================

void inicializarTablero(char tablero[FILAS][COLUMNAS])
{
    int i, j;

    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            tablero[i][j] = '.';
            // Asignamos '.' a cada casilla.
        }
    }
}

void mostrarTablero(char tablero[FILAS][COLUMNAS], int disparos)
{
    int i, j;

    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            printf("%c ", tablero[i][j]);
        }
        printf("\n");
    }

    printf("Disparos: %d\n", disparos);
}

void generarBarco(int *filaBarco, int *colBarco)
{
    *filaBarco = rand() % FILAS;
    *colBarco = rand() % COLUMNAS;

    // * significa "valor apuntado por el puntero"
    // Esto modifica la variable original.
}

int disparar(char tablero[FILAS][COLUMNAS], int filaBarco, int colBarco, int *disparos)
{
    int f, c;

    printf("Fila: ");
    scanf("%d", &f);

    printf("Columna: ");
    scanf("%d", &c);

    if (tablero[f][c] == 'A')
    {
        printf("Ya disparaste ahi.\n");
        return 0;
    }

    (*disparos)++;
    // (*disparos) significa "modificar el valor original"

    if (f == filaBarco && c == colBarco)
    {
        printf("Impacto!\n");
        return 1;
    }
    else
    {
        tablero[f][c] = 'A';
        printf("Agua.\n");
        return 0;
    }
}

void mostrarTableroFinal(char tablero[FILAS][COLUMNAS], int filaBarco, int colBarco, int hundido)
{
    int i, j;

    tablero[filaBarco][colBarco] = 'B';

    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            printf("%c ", tablero[i][j]);
        }
        printf("\n");
    }
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
