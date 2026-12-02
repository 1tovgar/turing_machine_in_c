#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "turing.h"

#define MAX_STEPS 10000

int main(int argc, char *argv[]) {
    const char *rules_file = NULL;
    const char *initial_tape = "";
    bool step_mode = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rules") == 0 && i + 1 < argc) rules_file = argv[++i];
        else if (strcmp(argv[i], "--tape") == 0 && i + 1 < argc) initial_tape = argv[++i];
        else if (strcmp(argv[i], "--step") == 0) step_mode = true;
        else {
            fprintf(stderr, "Использование: %s --rules <файл> --tape <слово> [--step для пошагового вывода]\n", argv[0]);
            return 1;
        }
    }
    if (!rules_file) {
        fprintf(stderr, "Ошибка: укажите --rules <файл>\n");
        return 1;
    }
    TuringMachine tm;
    if (!tm_init(&tm, rules_file, initial_tape)) return 1;

    /* TODO: Вывести начальное состояние tm_print_state(&tm, 10).
        В цикле до MAX_STEPS вызывать tm_step(&tm).
        В режиме step_mode ждать нажатия Enter (getchar()). */
        
    if (step_mode) {
        printf("\n\n\n\n\n\n\n\n\n\n\033[10A");
        printf("\033[s"); // Save the starting anchor point right above the loop
        fflush(stdout);
    }

    do {
        if (tm.step_count > MAX_STEPS) {
            fprintf(stderr, "Достигнуто максимальное количество операций (%d)\n", MAX_STEPS);
            return 1;
        }
        if (step_mode) {
            printf("\033[u");  // Jump to saved position
            printf("\033[0J"); // Clear everything from the cursor down

            tm_print_state(&tm, 10);

            fprintf(stdout, "Нажмите ENTER для продолжения...");
            fflush(stdout);
            char ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    } while (tm_step(&tm));

    fprintf(stdout, "\n======РЕЗУЛЬТАТ======\n");
    tm_print_tape(&tm);

    tm_free(&tm);
    return 0;
}