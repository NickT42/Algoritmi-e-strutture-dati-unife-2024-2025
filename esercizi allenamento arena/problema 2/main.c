#include <stdio.h>
#include <math.h>

int main() {
    FILE *input_fp = fopen("input.txt", "r");
    FILE *output_fp = fopen("output.txt", "w");

    int N;
    fscanf(input_fp, "%d\n", &N);

    for (int i = 0; i < N; i++) {
        int base, exp;
        int err_code = fscanf(input_fp, "%d %d\n", &base, &exp);

        if (err_code == EOF)
            break;

        // da scrivere su output.txt
        int res = pow(base, exp);
        fprintf(output_fp, "%d\n", res);
    }

    fclose(output_fp);
    fclose(input_fp);
}