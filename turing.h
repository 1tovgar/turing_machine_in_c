#ifndef TURING_H
#define TURING_H

#include <stddef.h>

#define MAX_STATE_LEN 32

typedef enum {
    MOVE_LEFT = 'L',
    MOVE_RIGHT = 'R',
    MOVE_STAY = 'S'
} MoveDir;

typedef struct {
    char current_state[MAX_STATE_LEN];
    char read_symbol;
    char next_state[MAX_STATE_LEN];
    char write_symbol;
    MoveDir direction;
} TMRule;

typedef struct TapeNode {
    char symbol;
    struct TapeNode *prev;
    struct TapeNode *next;
} TapeNode;

typedef struct {
    TapeNode *head;
    char current_state[MAX_STATE_LEN];
    TMRule *rules;
    size_t rules_count;
    size_t step_count;
} TuringMachine;

int tm_init(TuringMachine *tm, const char *rules_file, const char *initial_tape);
int tm_step(TuringMachine *tm);
void tm_print_state(const TuringMachine *tm, int window_radius);
void tm_print_tape(const TuringMachine *tm);
void tm_free(TuringMachine *tm);

#endif