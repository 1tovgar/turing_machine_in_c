#include "turing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BLANK_SYMBOL '_'
#define INITIAL_STATE "q0"
#define HALT_STATE "HALT"

static TapeNode *create_node(char symbol) {
    TapeNode *node = malloc(sizeof(TapeNode));
    if (!node) {
        perror("Ошибка выделения памяти");
        exit(EXIT_FAILURE);
    }

    node->symbol = symbol;
    node->prev = NULL;
    node->next = NULL;

    return node;
}

static void strip_comments_and_trim(char *line) {
    char *comment = strchr(line, '#');

    if (comment) *comment = '\0';

    size_t len = strlen(line);

    while (len > 0 && isspace((unsigned char)line[len - 1])) {
        line[--len] = '\0';
    }
}

int tm_init(TuringMachine *tm, const char *rules_file, const char *initial_tape) {
    memset(tm, 0, sizeof(TuringMachine));
    strncpy(tm->current_state, INITIAL_STATE, MAX_STATE_LEN - 1);
    FILE *file = fopen(rules_file, "r");

    if (!file) {
        perror("Не удалось открыть файл правил МТ");
        return 0;
    }

    char line[256];
    size_t capacity = 16;
    tm->rules = malloc(capacity * sizeof(TMRule));
        if (!tm->rules) {
            fclose(file);
        return 0;
    }

    int line_num = 0;
    while (fgets(line, sizeof(line), file)) {
        line_num++;
        strip_comments_and_trim(line);
        char *p = line;
        while (isspace((unsigned char)*p)) p++;
        if (*p == '\0') continue;

        if (tm->rules_count >= capacity) {
            capacity *= 2;
            TMRule *tmp = realloc(tm->rules, capacity * sizeof(TMRule));
            if (!tmp) {
                fclose(file);
                tm_free(tm);
                return 0;
            }
            tm->rules = tmp;
        }

        TMRule rule;
        char dir_char;
        int parsed = sscanf(p, "%31s %c -> %31s %c %c",
                            rule.current_state, &rule.read_symbol,
                            rule.next_state, &rule.write_symbol, &dir_char);
        if (parsed != 5 || (dir_char != 'L' && dir_char != 'R' && dir_char != 'S')) {
            fprintf(stderr, "Синтаксическая ошибка в строке %d: %s\n", line_num, p);
            fclose(file);
            tm_free(tm);
            return 0;
        }

        rule.direction = (MoveDir)dir_char;
        tm->rules[tm->rules_count++] = rule;
    }
    fclose(file);

    if (!initial_tape || initial_tape[0] == '\0') {
        tm->head = create_node(BLANK_SYMBOL);
    } else {
        TapeNode *prev_node = NULL;
        for (size_t i = 0; initial_tape[i] != '\0'; i++) {
            TapeNode *curr = create_node(initial_tape[i]);
            if (i == 0) tm->head = curr;
            else { prev_node->next = curr; curr->prev = prev_node; }
            prev_node = curr;
        }
    }
    return 1;
}

void tm_free(TuringMachine *tm) {
    if (!tm) return;
    free(tm->rules);
    tm->rules = NULL;
    if (tm->head) {
        TapeNode *curr = tm->head;
        while (curr->prev) curr = curr->prev;
        while (curr) {
            TapeNode *next = curr->next;
            free(curr);
            curr = next;
        }
    tm->head = NULL;
    }
}

/* --- САМОСТОЯТЕЛЬНАЯ РЕАЛИЗАЦИЯ --- */
int tm_step(TuringMachine *tm) {
    /* TODO 1: Если strcmp(tm->current_state, HALT_STATE) == 0 -> вернуть 0. */
    if (!strcmp(tm->current_state, HALT_STATE)) return 0;


    /* TODO 2: Найти правило по tm->current_state и tm->head->symbol. Если нет -> вернуть 0. */
    TMRule *rule = tm->rules;
    for (;
        rule <= (tm->rules + tm->rules_count)
        && (strcmp(rule->current_state, tm->current_state)
            || rule->read_symbol != tm->head->symbol);
        rule++
    );

    if (rule > tm->rules + tm->rules_count) return 0;

    /* TODO 3: Записать write_symbol, обновить current_state, увеличить step_count. */
    tm->head->symbol = rule->write_symbol;
    strncpy(tm->current_state, rule->next_state, MAX_STATE_LEN);
    tm->step_count += 1;

    /* TODO 4: Сдвинуть головку (MOVE_LEFT / MOVE_RIGHT / MOVE_STAY).
    При выходе за край ленты (prev == NULL или next == NULL) создать узел BLANK_SYMBOL. */
    if (rule->direction == MOVE_LEFT){
        if (!tm->head->prev){
            tm->head->prev = create_node(BLANK_SYMBOL);
            tm->head->prev->next = tm->head;
        }
        tm->head = tm->head->prev;
    } else if (rule->direction == MOVE_RIGHT){
        if (!tm->head->next){
            tm->head->next = create_node(BLANK_SYMBOL);
            tm->head->next->prev = tm->head;
        }
        tm->head = tm->head->next;
    }

    return 1;
}

void tm_print_state(const TuringMachine *tm, int window_radius) {
    /* TODO 5: Отступить от tm->head влево на window_radius узлов, вывести (2*window_radius+1)
    символов ленты, текущее состояние и указатель '^' строго под головкой. */

    putchar('\n');

    TapeNode *cur_node = tm->head;
    int offset = 0, blanks = 0;

    for (; offset < window_radius; offset++){
        if (!cur_node->prev){
            blanks += 1;
            putchar(BLANK_SYMBOL);
            continue;
        }

        cur_node = cur_node->prev;
    }

    for (int i = blanks; i< ((2*window_radius) + 1); i++){
        if (!cur_node){
            putchar(BLANK_SYMBOL);
            continue;
        }

        putchar(cur_node->symbol);
        cur_node = cur_node->next;
    }

    printf(" %s\n", tm->current_state);

    for (int i = 0; i < offset; i++) putchar(' ');
    printf("^\n");

}

void tm_print_tape(const TuringMachine *tm){
    TapeNode *node = tm->head;
    for (; node->prev; node=node->prev);
    for (; node->next; node=node->next){
        if (node->symbol != BLANK_SYMBOL) putchar(node->symbol);
    }
    putchar('\n');
}