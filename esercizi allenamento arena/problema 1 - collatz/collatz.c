#include <stdio.h>
#include <stdbool.h>

int collatz(int n) {
    int num_steps = 1;

    while (n != 1) {
        if (n % 2 == 0)
            n /= 2;
        else 
            n = 3 * n + 1;
        num_steps++;
    }

    return num_steps;
}

int main() {
    FILE *fp_input = fopen("input.txt", "r");
    FILE *fp_output = fopen("result.txt", "w");

    while (1) {
        int num;
        int err_code = fscanf(fp_input, "%d\n", &num);

        if (err_code == -1)
            break;

        int val = collatz(num);
        printf("%d %d\n", num, val);
        fprintf(fp_output, "%d\n", val);
    }
    fclose(fp_input);
    fclose(fp_output);
}