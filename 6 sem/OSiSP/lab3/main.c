#include <stdio.h>
#include <stdlib.h>
#include "morse.h"

int main(int argc, char *argv[]) {

				print_morse_table();

    FILE *input = stdin;
    FILE *output = stdout;

    if (argc > 1) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            perror("Ошибка открытия входного файла");
            return 1;
        }
    }
    if (argc > 2) {
        output = fopen(argv[2], "w");
        if (output == NULL) {
            perror("Ошибка открытия выходного файла");
            fclose(input);
            return 1;
        }
    }

    int c;
    while ((c = fgetc(input)) != EOF) {
        char character = (char)c;
        int ascii_code = (int)character;

        const char *morse = char_to_morse(character);

        printf("Символ: '%c' (ASCII: %d) -> ", character, ascii_code);
        if (morse[0] != '\0') {
            printf("Морзе: '%s'\n", morse);
            fprintf(output, "%s ", morse);
        } else {
            printf("Пропущен (неподдерживаемый символ)\n");
        }
    }

    if (input != stdin) fclose(input);
    if (output != stdout) fclose(output);

    return 0;
}