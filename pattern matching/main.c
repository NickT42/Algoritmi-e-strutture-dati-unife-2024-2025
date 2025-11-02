#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include "rabin_karp.h"

void NaivePatternMatching(char *text, char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);
    // nell'ultima iterazione di entrambi i loop: s = n - m, j = m-1 --> s+j = n-m + m - 1 = n-1
    for (int s = 0; s <= n-m; s++) {
        bool valid = true;
        for (int j = 0; j < m; j++) {
            if (text[s+j] != pattern[j]) {
                valid = false;
                break;
            }
        }

        if (valid)
            printf("Shift: %d\n", s);
    }
}


char* getFileContents(char *filename) {
    FILE *in_file = fopen(filename, "r");

    if (in_file == NULL) {
        printf("Errore nell'apertura del file \"%s\"!\n", filename);
        exit(1);
    }

    fseek(in_file, 0, SEEK_END);
    long file_size = ftell(in_file);
    fseek(in_file, 0, SEEK_SET);

    char *buffer = malloc(sizeof(char) * file_size + 1);

    fread(buffer, file_size, 1, in_file);

    fclose(in_file);

    buffer[file_size] = '\0'; // aggiungi manualmente il terminatore di stringa
    return buffer;
}

int main() {
    char *text_content = getFileContents("text.txt");

    printf("%s\n", text_content);
    char pattern[] = "ipsum\0";
    printf("Naive pattern matching: \n");
    NaivePatternMatching(text_content, pattern);
    
    printf("\n\nRabinKarp Naive: \n");
    RabinKarpPM_Naive(text_content, pattern, 5);

    free(text_content);
    return 0;
}