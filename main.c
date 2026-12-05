#include <stdio.h>

#define MAX 10

/* Intercambia dos valores enteros usando punteros */
void intercambiar(int *a, int *b) {
    int aux = *a;
    *a = *b;
    *b = aux;
}

/* Muestra todas las entradas cargadas y su estado */
void mostrarEntradas(int numeros[], int horas[], int cantidad) {
    int i;
    if (cantidad == 0) {
        printf("\n[AVISO] No hay entradas cargadas.\n");
        return;
    }

    printf("\n--- ENTRADAS REGISTRADAS ---\n");
    for (i = 0; i < cantidad; i++) {
        printf("Entrada #%d | Horas/Dias: %d | Estado: %s\n",
               numeros[i],
               horas[i],
               (horas[i] > 0) ? "ACTIVA" : "VENCIDA");
    }
}

/* Agrega una entrada validando que las horas/dias sean mayores a 0 */
void agregarEntrada(int numeros[], int horas[], int *pCant) {
    int num, h;

    if (*pCant >= MAX) {
        printf("\n[ERROR] Se alcanzo el maximo de entradas.\n");
        return;
    }

    printf("\nIngrese el numero de entrada: ");
    scanf("%d", &num);

    printf("Ingrese las horas/dias asignados: ");
    scanf("%d", &h);

    if (h <= 0) {
        printf("[ERROR] El valor debe ser mayor a 0.\n");
        return;
    }

    numeros[*pCant] = num;
    horas[*pCant] = h;
    (*pCant)++;
    printf("[OK] Entrada agregada correctamente.\n");
}

/* Actualiza el valor de horas/dias de una entrada existente */
void actualizarEntrada(int numeros[], int horas[], int cantidad) {
    int buscado, nuevasHoras, i, pos = -1;

    if (cantidad == 0) {
        printf("\n[AVISO] No hay entradas para actualizar.\n");
        return;
    }

    printf("\nIngrese el numero de entrada a actualizar: ");
    scanf("%d", &buscado);

    for (i = 0; i < cantidad; i++) {
        if (numeros[i] == buscado) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("[ERROR] No se encontro la entrada #%d.\n", buscado);
        return;
    }

    printf("Ingrese el nuevo valor (mayor a 0): ");
    scanf("%d", &nuevasHoras);

    if (nuevasHoras <= 0) {
        printf("[ERROR] El valor debe ser mayor a 0.\n");
        return;
    }

    horas[pos] = nuevasHoras;
    printf("[OK] Entrada #%d actualizada.\n", buscado);
}

/* Elimina una entrada corriendo los elementos siguientes hacia atras */
void eliminarEntrada(int numeros[], int horas[], int *pCant) {
    int buscado, i, pos = -1;

    if (*pCant == 0) {
        printf("\n[AVISO] No hay entradas para eliminar.\n");
        return;
    }

    printf("\nIngrese el numero de entrada a eliminar: ");
    scanf("%d", &buscado);

    for (i = 0; i < *pCant; i++) {
        if (numeros[i] == buscado) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("[ERROR] No se encontro la entrada #%d.\n", buscado);
        return;
    }

    for (i = pos; i < *pCant - 1; i++) {
        numeros[i] = numeros[i + 1];
        horas[i] = horas[i + 1];
    }

    (*pCant)--;
    printf("[OK] Entrada #%d eliminada.\n", buscado);
}

/* Ordena por burbuja segun horas/dias (de menor a mayor) */
void ordenarPorHorasBurbuja(int numeros[], int horas[], int cantidad) {
    int i, j;

    if (cantidad < 2) {
        printf("\n[AVISO] Hacen falta al menos 2 entradas para ordenar.\n");
        return;
    }

    for (i = 0; i < cantidad - 1; i++) {
        for (j = 0; j < cantidad - 1 - i; j++) {
            if (horas[j] > horas[j + 1]) {
                intercambiar(&horas[j], &horas[j + 1]);
                intercambiar(&numeros[j], &numeros[j + 1]);
            }
        }
    }

    printf("[OK] Entradas ordenadas de menor a mayor por horas/dias.\n");
}

/* Ordena por burbuja segun numero de entrada (necesario para busqueda binaria) */
void ordenarPorNumeroBurbuja(int numeros[], int horas[], int cantidad) {
    int i, j;

    for (i = 0; i < cantidad - 1; i++) {
        for (j = 0; j < cantidad - 1 - i; j++) {
            if (numeros[j] > numeros[j + 1]) {
                intercambiar(&numeros[j], &numeros[j + 1]);
                intercambiar(&horas[j], &horas[j + 1]);
            }
        }
    }
}

/* Busqueda secuencial: revisa posicion por posicion */
int busquedaSecuencial(int numeros[], int cantidad, int buscado) {
    int i;
    for (i = 0; i < cantidad; i++) {
        if (numeros[i] == buscado) {
            return i;
        }
    }
    return -1;
}

/* Busqueda binaria: ordena por numero y divide el rango a la mitad */
int busquedaBinaria(int numeros[], int horas[], int cantidad, int buscado) {
    int izq = 0, der = cantidad - 1, medio;

    ordenarPorNumeroBurbuja(numeros, horas, cantidad);

    while (izq <= der) {
        medio = (izq + der) / 2;
        if (numeros[medio] == buscado) {
            return medio;
        } else if (numeros[medio] < buscado) {
            izq = medio + 1;
        } else {
            der = medio - 1;
        }
    }

    return -1;
}

/* Calcula total, las 2 entradas con menor valor y las 2 con mayor valor */
void mostrarEstadisticas(int numeros[], int horas[], int cantidad) {
    int i, total = 0;
    int copiaNum[MAX], copiaHoras[MAX];

    if (cantidad == 0) {
        printf("\n[AVISO] No hay entradas para calcular estadisticas.\n");
        return;
    }

    /* Copiamos los vectores para no alterar el orden actual del usuario */
    for (i = 0; i < cantidad; i++) {
        copiaNum[i] = numeros[i];
        copiaHoras[i] = horas[i];
        total += horas[i];
    }

    /* Ordenamos la copia de menor a mayor */
    for (i = 0; i < cantidad - 1; i++) {
        int j;
        for (j = 0; j < cantidad - 1 - i; j++) {
            if (copiaHoras[j] > copiaHoras[j + 1]) {
                intercambiar(&copiaHoras[j], &copiaHoras[j + 1]);
                intercambiar(&copiaNum[j], &copiaNum[j + 1]);
            }
        }
    }

    printf("\n--- ESTADISTICAS DEL SISTEMA ---\n");
    printf("Total acumulado de horas/dias: %d\n", total);

    printf("\nMenores valores (minimos):\n");
    printf("1ro menor: Entrada #%d (%d)\n", copiaNum[0], copiaHoras[0]);
    if (cantidad >= 2) {
        printf("2do menor: Entrada #%d (%d)\n", copiaNum[1], copiaHoras[1]);
    } else {
        printf("2do menor: No hay una segunda entrada cargada.\n");
    }

    printf("\nMayores valores (maximos):\n");
    printf("1ro mayor: Entrada #%d (%d)\n", copiaNum[cantidad - 1], copiaHoras[cantidad - 1]);
    if (cantidad >= 2) {
        printf("2do mayor: Entrada #%d (%d)\n", copiaNum[cantidad - 2], copiaHoras[cantidad - 2]);
    } else {
        printf("2do mayor: No hay una segunda entrada cargada.\n");
    }
}

int main(void) {
    int numeros[MAX];
    int horas[MAX];
    int cantidad = 0;
    int opcion, buscado, pos;

    do {
        printf("\n=== SISTEMA INTEGRAL DE ENTRADAS (DESAFIO 04) ===\n");
        printf("1. Agregar entrada\n");
        printf("2. Actualizar entrada\n");
        printf("3. Eliminar entrada\n");
        printf("4. Mostrar entradas\n");
        printf("5. Ordenar por horas/dias (Burbuja)\n");
        printf("6. Buscar entrada (Secuencial)\n");
        printf("7. Buscar entrada (Binaria)\n");
        printf("8. Ver estadisticas (Total, 2 maximos y 2 minimos)\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                agregarEntrada(numeros, horas, &cantidad);
                break;
            case 2:
                actualizarEntrada(numeros, horas, cantidad);
                break;
            case 3:
                eliminarEntrada(numeros, horas, &cantidad);
                break;
            case 4:
                mostrarEntradas(numeros, horas, cantidad);
                break;
            case 5:
                ordenarPorHorasBurbuja(numeros, horas, cantidad);
                break;
            case 6:
                if (cantidad == 0) {
                    printf("\n[AVISO] No hay entradas para buscar.\n");
                } else {
                    printf("\nIngrese numero de entrada a buscar (secuencial): ");
                    scanf("%d", &buscado);
                    pos = busquedaSecuencial(numeros, cantidad, buscado);
                    if (pos != -1) {
                        printf("[ENCONTRADA] Entrada #%d | Horas/Dias: %d\n", numeros[pos], horas[pos]);
                    } else {
                        printf("[NO ENCONTRADA] No existe la entrada #%d.\n", buscado);
                    }
                }
                break;
            case 7:
                if (cantidad == 0) {
                    printf("\n[AVISO] No hay entradas para buscar.\n");
                } else {
                    printf("\nIngrese numero de entrada a buscar (binaria): ");
                    scanf("%d", &buscado);
                    pos = busquedaBinaria(numeros, horas, cantidad, buscado);
                    if (pos != -1) {
                        printf("[ENCONTRADA] Entrada #%d | Horas/Dias: %d\n", numeros[pos], horas[pos]);
                    } else {
                        printf("[NO ENCONTRADA] No existe la entrada #%d.\n", buscado);
                    }
                }
                break;
            case 8:
                mostrarEstadisticas(numeros, horas, cantidad);
                break;
            case 0:
                printf("\nSaliendo del sistema...\n");
                break;
            default:
                printf("\n[ERROR] Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}
