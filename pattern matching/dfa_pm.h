#ifndef DFA_PM
#define DFA_PM

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

inline int _max(int a, int b) {
    return (a>b)?a:b;
}

int* computeDelta(char *P, char *S) {
    int m = (int)strlen(P);
    int sigma_size = (int)strlen(S);

    // Alloco (m+1) righe × sigma_size colonne
    int *delta = (int*) malloc(sizeof(int) * (m + 1) * sigma_size);
    if (!delta) {
        fprintf(stderr, "Errore malloc\n");
        exit(1);
    }

    // Per ogni stato q = 0..m
    for (int q = 0; q <= m; q++) {
        // Per ogni carattere a ∈ Σ
        for (int j = 0; j < sigma_size; j++) {
            char a = S[j];

            // k = min(m, q+1)
            int k = ( (q + 1) < m ? (q + 1) : m );
            bool matches;

            // do ... while, come da pseudo‐codice
            do {
                if (k == 0) {
                    // k = 0 -> prefisso vuoto, è sempre valido
                    matches = true;
                }
                else if (k == q + 1) {
                    // Caso k = q+1 (solo se q < m):
                    //   devo verificare che P[q] == a.
                    if (q < m && P[q] == a) {
                        matches = true;
                    } else {
                        matches = false;
                    }
                }
                else {
                    // Caso 1 <= k <= q:
                    //   1) confronto P[0..k-2] con P[(q+1-k)..(q-1)]
                    //   2) confronto P[k-1] con a
                    matches = true;
                    int start = (q + 1 - k);
                    // controlla i primi (k-1) caratteri
                    for (int l = 0; l < k - 1; l++) {
                        if (P[l] != P[start + l]) {
                            matches = false;
                            break;
                        }
                    }
                    // se i primi (k-1) coincidono, controllo l'ultimo
                    if (matches && P[k - 1] != a) {
                        matches = false;
                    }
                }

                if (!matches) {
                    k--;
                }
            } while (!matches);

            delta[q * sigma_size + j] = k;
        }
    }

    return delta;
}

void DFAPatternMatching(char *T, char *S, char *P) {
    int *delta = computeDelta(P, S);
    int n = strlen(T);
    int m = strlen(S);

    for (int i = 0; i < n; i++) {
        int q = delta[q * m + T[i]];
    }


    free(delta);
}

#endif