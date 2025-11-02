#include "rabin_karp.h"

// Dato un carattere dell'alfabeto ch ritorna il valore numerico ad esso assiociato,
// e utilizzato per l'algoritmo Rabin Karp
int getValueFromCharacter(char ch) {
    // Numeri da [0, 25] presi dalle lettere minuscole
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';

    // Numeri da [26, 51] presi dalle lettere maiuscole
    else if (ch >= 'A' && ch <= 'Z')
        return ch - 39; // - 65 (per shift a 0 da ord('A') + 26 (i primi 25 valori sono presi dalle lettere minuscole)

    else if (ch == ',')
        return 52;
    else if (ch == '.')
        return 53;
    else if (ch == ' ')
        return 54;  
    
    printf("Errore: provando a chiamare getValueFromCharacter su carattere \"%c\"\n", ch);
    return -1;
}

// data una stringa str, ritorna il valore numerico di str[0, ..., length-1] nella data base con i valori
// delle varie lettere ritornate da getValueFromCharacter()
unsigned long RabinKarpPM_Naive_GetStringValue(char *str, unsigned int base, int length) {
    unsigned long t = 0;
    for (int i = 0; i < length; i++) {
        int a_i = getValueFromCharacter(str[i]);
        t += a_i * pow(base, length-i-1);
    }
    return t;
}

void RabinKarpPM_Naive(char *text, char* pattern, unsigned int base) {
    int n = strlen(text);
    int m = strlen(pattern);

    // calcola t0
    unsigned long t = RabinKarpPM_Naive_GetStringValue(text, base, m);
    unsigned long p = RabinKarpPM_Naive_GetStringValue(pattern, base, m);
    

    for (int s = 0; s < n-m; s++) {
        //printf("p : %d | t : %d\n", p, t);
        if (t == p)
            printf("Shift: %d\n", s);

        t -= getValueFromCharacter(text[s]) * pow(base, m-1); // rimuovi cifra più significativa (più a sx)
        t *= base; // shifta l'ordine logico delle cifre
        t += getValueFromCharacter(text[s+m]); // somma il nuovo valore
    }
    
}