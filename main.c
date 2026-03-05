#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "computer.h"

static void pauseEnter(void) {
    printf("\nApasa ENTER pentru a continua...");
    fflush(stdout);
    getchar();
}

int main(void) {
    createList();
    int opt;

    do {
        printf("\n========== MENIU (Lista simplu inlantuita - Computer) ==========\n");
        printf("1.  Crearea listei in memoria dinamica\n");
        printf("2.  Introducerea informatiei despre elementele listei de la tastatura\n");
        printf("3.  Afisarea informatiei despre elementele listei la ecran (cu adrese)\n");
        printf("4.  Cautarea elementului in lista (dupa model)\n");
        printf("5.  Modificarea campurilor unui element din lista (dupa model)\n");
        printf("6.  Determinarea adresei ultimului element din lista\n");
        printf("7.  Determinarea lungimii listei (numarul de elemente)\n");
        printf("8.  Interschimbarea a doua elemente indicate (dupa index)\n");
        printf("9.  Sortarea listei (dupa pret)\n");
        printf("10. Eliberarea memoriei alocate pentru lista\n");
        printf("0.  Iesire\n");
        printf("Optiunea: ");

        if (scanf("%d", &opt) != 1) {
            flushLine();
            printf("Optiune invalida!\n");
            continue;
        }
        flushLine();

        switch (opt) {
            case 1: {
                freeList();
                createList();
                printf("Lista a fost creata / resetata.\n");
                pauseEnter();
                break;
            }
            case 2: {
                int n;
                printf("Numar elemente: ");
                if (scanf("%d", &n) != 1 || n < 0) {
                    flushLine();
                    printf("N invalid!\n");
                    pauseEnter();
                    break;
                }
                flushLine();
                inputN(n);
                pauseEnter();
                break;
            }
            case 3: {
                printListWithAddresses();
                pauseEnter();
                break;
            }
            case 4: {
                char model[STR];
                readLine("Introdu modelul cautat: ", model, STR);
                Node* p = searchByModel(model);
                if (!p) printf("Nu s-a gasit.\n");
                else {
                    printf("Gasit: cur=%p next=%p | ", (void*)p, (void*)p->next);
                    printComputer(&p->info);
                }
                pauseEnter();
                break;
            }
            case 5: {
                char model[STR];
                readLine("Introdu modelul de modificat: ", model, STR);
                if (modifyByModel(model)) printf("Modificat cu succes.\n");
                else printf("Nu exista element cu acest model.\n");
                pauseEnter();
                break;
            }
            case 6: {
                Node* p = lastNode();
                if (!p) printf("Lista este goala.\n");
                else printf("Ultimul element: adresa=%p (next=%p)\n", (void*)p, (void*)p->next);
                pauseEnter();
                break;
            }
            case 7: {
                printf("Lungimea listei = %d\n", lengthList());
                pauseEnter();
                break;
            }
            case 8: {
                int i, j;
                printf("Index i = "); if (scanf("%d", &i) != 1) { flushLine(); break; }
                printf("Index j = "); if (scanf("%d", &j) != 1) { flushLine(); break; }
                flushLine();

                if (swapByIndex(i, j)) printf("Interschimbare reusita.\n");
                else printf("Eroare: index invalid.\n");
                pauseEnter();
                break;
            }
            case 9: {
                int asc;
                printf("1 = crescator, 0 = descrescator: ");
                if (scanf("%d", &asc) != 1) { flushLine(); break; }
                flushLine();

                sortByPrice(asc ? 1 : 0);
                printf("Sortare efectuata.\n");
                pauseEnter();
                break;
            }
            case 10: {
                freeList();
                printf("Memoria a fost eliberata.\n");
                pauseEnter();
                break;
            }
            case 0:
                break;
            default:
                printf("Optiune inexistenta.\n");
                pauseEnter();
        }

    } while (opt != 0);

    freeList();
    return 0;
}
