#include <stdio.h>
#include <string.h>

#define MAX_STATES 20
#define MAX_SYMBOLS 20
#define MAX_INPUT 100

char state[MAX_STATES][20];
char symbol[MAX_SYMBOLS][20];

int transition[MAX_STATES][MAX_SYMBOLS];
int finalState[MAX_STATES];

int nStates, nSymbols;
int startState;
int nFinal;


/* Find state index */
int findState(char name[])
{
    int i;

    for(i = 0; i < nStates; i++)
    {
        if(strcmp(state[i], name) == 0)
            return i;
    }

    return -1;
}


/* Find symbol index */
int findSymbol(char ch)
{
    char temp[2];

    temp[0] = ch;
    temp[1] = '\0';

    int i;

    for(i = 0; i < nSymbols; i++)
    {
        if(strcmp(symbol[i], temp) == 0)
            return i;
    }

    return -1;
}


/* Check whether state is final */
int isFinal(int s)
{
    int i;

    for(i = 0; i < nFinal; i++)
    {
        if(finalState[i] == s)
            return 1;
    }

    return 0;
}


/* Display transition table */
void displayTable()
{
    int i, j;

    printf("\n\n========== DFA TRANSITION TABLE ==========\n\n");

    printf("%-12s", "STATE");

    for(j = 0; j < nSymbols; j++)
    {
        printf("%-12s", symbol[j]);
    }

    printf("\n");

    printf("--------------------------------------------\n");

    for(i = 0; i < nStates; i++)
    {
        printf("%-12s", state[i]);

        for(j = 0; j < nSymbols; j++)
        {
            if(transition[i][j] == -1)
                printf("%-12s", "-");
            else
                printf("%-12s", state[transition[i][j]]);
        }

        if(i == startState)
            printf(" <-- START");

        if(isFinal(i))
            printf(" <-- FINAL");

        printf("\n");
    }

    printf("\n============================================\n");
}


/*
    Tokenization

    The DFA is restarted from the character
    immediately after every recognized token.
*/
void tokenize(char input[])
{
    int start = 0;
    int length = strlen(input);

    int firstToken = 1;

    printf("\n\n========== TOKENIZATION ==========\n\n");

    printf("Input : %s\n\n", input);

    printf("Tokens : ");

    while(start < length)
    {
        int current = startState;

        int i;
        int lastFinal = -1;

        /*
         * Scan forward from 'start'
         */
        for(i = start; i < length; i++)
        {
            int sym = findSymbol(input[i]);

            /*
             * Invalid symbol
             */
            if(sym == -1)
                break;

            /*
             * Follow transition
             */
            current = transition[current][sym];

            /*
             * No transition
             */
            if(current == -1)
                break;

            /*
             * Remember the latest final state
             */
            if(isFinal(current))
            {
                lastFinal = i;
            }
        }


        /*
         * A valid token was found
         */
        if(lastFinal != -1)
        {
            int j;

            /*
             * Print | between tokens
             */
            if(!firstToken)
                printf(" | ");

            /*
             * Print token
             */
            for(j = start; j <= lastFinal; j++)
            {
                printf("%c", input[j]);
            }

            firstToken = 0;

            /*
             * Restart DFA from character
             * immediately after the token
             */
            start = lastFinal + 1;
        }

        /*
         * No final state was reached.
         *
         * Move forward by one character and
         * try to find a token starting there.
         */
        else
        {
            start++;
        }
    }

    printf("\n\n==================================\n");
}


int main()
{
    int i, j;

    char temp[20];
    char input[MAX_INPUT];


    printf("========== DFA LEXER ==========\n");


    /*
     * Number of states
     */
    printf("\nEnter Number of States : ");
    scanf("%d", &nStates);


    /*
     * State names
     */
    printf("Enter State Names : ");

    for(i = 0; i < nStates; i++)
    {
        scanf("%s", state[i]);
    }


    /*
     * Number of symbols
     */
    printf("\nEnter Number of Symbols : ");
    scanf("%d", &nSymbols);


    /*
     * Symbols
     */
    printf("Enter Symbols : ");

    for(i = 0; i < nSymbols; i++)
    {
        scanf("%s", symbol[i]);
    }


    /*
     * Start state
     */
    printf("\nEnter Start State : ");
    scanf("%s", temp);

    startState = findState(temp);


    /*
     * Final states
     */
    printf("\nEnter Number of Final States : ");
    scanf("%d", &nFinal);

    printf("Enter Final State Names : ");

    for(i = 0; i < nFinal; i++)
    {
        scanf("%s", temp);

        finalState[i] = findState(temp);
    }


    /*
     * Transition table
     */
    printf("\nEnter Transition Table\n");
    printf("(Enter state name or -1 if no transition)\n\n");

    for(i = 0; i < nStates; i++)
    {
        printf("Transitions from %s:\n", state[i]);

        for(j = 0; j < nSymbols; j++)
        {
            printf("On %s -> ", symbol[j]);

            scanf("%s", temp);

            if(strcmp(temp, "-1") == 0)
            {
                transition[i][j] = -1;
            }
            else
            {
                transition[i][j] = findState(temp);
            }
        }

        printf("\n");
    }


    /*
     * Display DFA table
     */
    displayTable();


    /*
     * Input string
     */
    printf("\nEnter Input String : ");
    scanf("%s", input);


    /*
     * Tokenize
     */
    tokenize(input);


    printf("\nProgram Terminated.\n");

    return 0;
}
