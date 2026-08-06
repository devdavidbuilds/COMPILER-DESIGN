#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STATES 20
#define MAX_SYMBOLS 20
#define MAX_STR_LEN 100
#define MAX_NAME_LEN 10

// Global variables for DFA configuration
char states[MAX_STATES][MAX_NAME_LEN];
char symbols[MAX_SYMBOLS][MAX_NAME_LEN];
int transition_table[MAX_STATES][MAX_SYMBOLS];
char final_states[MAX_STATES][MAX_NAME_LEN];

int num_states;
int num_symbols;
int num_final;
int start_state_idx;

// 1. Find the index of a given state name
int findstate(char *state_name) {
    int i;
    for (i = 0; i < num_states; i++) {
        if (strcmp(states[i], state_name) == 0) {
            return i;
        }
    }
    return -1;
}

// 2. Find the index of a given symbol
int findsymbol(char *symbol_name) {
    int i;
    for (i = 0; i < num_symbols; i++) {
        if (strcmp(symbols[i], symbol_name) == 0) {
            return i;
        }
    }
    return -1;
}

// 3. Check if the given state index belongs to a final state
bool isfinal(int state_idx) {
    int i;
    if (state_idx == -1) return false;
    for (i = 0; i < num_final; i++) {
        if (strcmp(states[state_idx], final_states[i]) == 0) {
            return true;
        }
    }
    return false;
}

// 4. Trace the input string through the DFA and show step-by-step tokenisation
bool checkstring(char *str) {
    int current_state_idx = start_state_idx;
    int len = strlen(str);
    int i;

    printf("\n--- Tokenisation Trace ---\n");
    printf("Start State: %s\n", states[current_state_idx]);

    for (i = 0; i < len; i++) {
        char current_char[2] = { str[i], '\0' };
        int symbol_idx = findsymbol(current_char);

        // If symbol is not part of the alphabet
        if (symbol_idx == -1) {
            printf("[Step %d]: Character '%c' -> ERROR: Not in alphabet. Tokenisation halted.\n", i + 1, str[i]);
            return false;
        }

        int next_state_idx = transition_table[current_state_idx][symbol_idx];

        // If there is no valid transition defined (dead end)
        if (next_state_idx == -1) {
            printf("[Step %d]: State (%s) -- read '%c' --> ERROR: No transition defined (Dead End). Tokenisation halted.\n",
                   i + 1, states[current_state_idx], str[i]);
            return false;
        }

        printf("[Step %d]: State (%s) -- read '%c' --> Next State (%s)\n",
               i + 1, states[current_state_idx], str[i], states[next_state_idx]);

        current_state_idx = next_state_idx;
    }

    printf("Final Landing State: %s\n", states[current_state_idx]);
    return isfinal(current_state_idx);
}

// 5. Main function handling matrix inputs and the menu loop
int main(void) {
    char start_state_name[MAX_NAME_LEN];
    char temp_state_name[MAX_NAME_LEN];
    int choice;
    char input_string[MAX_STR_LEN];
    int i, j;

    // Input States
    printf("Enter no of states: ");
    if (scanf("%d", &num_states) != 1) return 1;
    printf("Enter state names:\n");
    for (i = 0; i < num_states; i++) {
        if (scanf("%s", states[i]) != 1) return 1;
    }

    // Input Alphabet Symbols
    printf("Enter no of symbols: ");
    if (scanf("%d", &num_symbols) != 1) return 1;
    printf("Enter symbols:\n");
    for (i = 0; i < num_symbols; i++) {
        if (scanf("%s", symbols[i]) != 1) return 1;
    }

    // Input Start State
    printf("Enter Start State: ");
    if (scanf("%s", start_state_name) != 1) return 1;
    start_state_idx = findstate(start_state_name);

    // Input Final States
    printf("Enter no of final state: ");
    if (scanf("%d", &num_final) != 1) return 1;
    printf("Enter final state name:\n");
    for (i = 0; i < num_final; i++) {
        if (scanf("%s", final_states[i]) != 1) return 1;
    }

    // Input Matrix Block
    printf("\nEnter transition table matrix (Rows = States, Columns = Symbols):\n");
    printf("Use 'NULL' or '-' for undefined paths.\n\n");

    // Print column headers visually to assist input
    printf("\t");
    for (j = 0; j < num_symbols; j++) {
        printf("%s\t", symbols[j]);
    }
    printf("\n");

    for (i = 0; i < num_states; i++) {
        printf("%s:\t", states[i]);
        for (j = 0; j < num_symbols; j++) {
            if (scanf("%s", temp_state_name) != 1) return 1;
            transition_table[i][j] = findstate(temp_state_name);
        }
    }

    // Menu Selection Loop for checking strings
    do {
        printf("\n--- MENU ---");
        printf("\n1. Enter string and check tokenisation");
        printf("\n2. Exit");
        printf("\nEnter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter the string to check: ");
                if (scanf("%s", input_string) != 1) break;

                if (checkstring(input_string)) {
                    printf("\nResult: The string is SUCCESSFULY Tokenisable (Reached Final State).\n");
                } else {
                    printf("\nResult: The string is NOT Tokenisable (Failed to reach Final State).\n");
                }
                break;
            case 2:
                printf("Exiting application.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 2);

    return 0;
}
