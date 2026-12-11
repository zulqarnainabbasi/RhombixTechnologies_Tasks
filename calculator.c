#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define OK            0
#define INVALID_INPUT 1
#define DIV_BY_ZERO   2

double add(double a, double b)      { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }

/* Returns 1 if the text is a valid number, otherwise 0 */
int parse_number(const char *s, double *out) {
    char *end;
    if (s == NULL || *s == '\0') return 0;   /* empty input */
    *out = strtod(s, &end);
    if (*end != '\0') return 0;              /* letters or symbols found */
    return isfinite(*out);
}

/* Runs one calculation and returns OK, INVALID_INPUT or DIV_BY_ZERO */
int calculate(const char *a_str, char op, const char *b_str, double *result) {
    double a, b;
    if (!parse_number(a_str, &a) || !parse_number(b_str, &b)) return INVALID_INPUT;
    switch (op) {
        case '+': *result = add(a, b);      break;
        case '-': *result = subtract(a, b); break;
        case '*': *result = multiply(a, b); break;
        case '/':
            if (b == 0) return DIV_BY_ZERO;
            *result = a / b;
            break;
        default: return INVALID_INPUT;
    }
    return OK;
}

typedef struct {
    const char *id;
    const char *a;
    char op;
    const char *b;
    int expected_status;
    double expected_result;
} TestCase;

TestCase tests[] = {
    {"ADD_01", "5", '+', "3", OK, 8},
    {"ADD_02", "-4", '+', "-6", OK, -10},
    {"ADD_03", "10", '+', "-4", OK, 6},
    {"ADD_04", "7", '+', "0", OK, 7},
    {"ADD_05", "2.5", '+', "1.5", OK, 4},
    {"ADD_06", "999999999", '+', "1", OK, 1000000000},
    {"ADD_07", "abc", '+', "5", INVALID_INPUT, 0},
    {"ADD_08", "5", '+', "", INVALID_INPUT, 0},

    {"SUB_01", "9", '-', "4", OK, 5},
    {"SUB_02", "3", '-', "8", OK, -5},
    {"SUB_03", "5", '-', "-2", OK, 7},
    {"SUB_04", "6", '-', "0", OK, 6},
    {"SUB_05", "7", '-', "7", OK, 0},
    {"SUB_06", "5.5", '-', "2.5", OK, 3},
    {"SUB_07", "abc", '-', "5", INVALID_INPUT, 0},
    {"SUB_08", "5", '-', "", INVALID_INPUT, 0},

    {"MUL_01", "6", '*', "4", OK, 24},
    {"MUL_02", "-3", '*', "5", OK, -15},
    {"MUL_03", "-4", '*', "-2", OK, 8},
    {"MUL_04", "9", '*', "0", OK, 0},
    {"MUL_05", "2.5", '*', "4", OK, 10},
    {"MUL_06", "99999", '*', "99999", OK, 9999800001.0},
    {"MUL_07", "abc", '*', "5", INVALID_INPUT, 0},
    {"MUL_08", "5", '*', "", INVALID_INPUT, 0},

    {"DIV_01", "12", '/', "4", OK, 3},
    {"DIV_02", "-10", '/', "2", OK, -5},
    {"DIV_03", "-8", '/', "-2", OK, 4},
    {"DIV_04", "0", '/', "5", OK, 0},
    {"DIV_05", "7", '/', "2", OK, 3.5},
    {"DIV_06", "5", '/', "0", DIV_BY_ZERO, 0},
    {"DIV_07", "abc", '/', "5", INVALID_INPUT, 0},
    {"DIV_08", "5", '/', "", INVALID_INPUT, 0}
};

int main() {
    int total = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;
    int i;

    printf("%-8s %-22s %-24s %s\n", "ID", "Input", "Actual Result", "Status");
    printf("--------------------------------------------------------------\n");

    for (i = 0; i < total; i++) {
        double result = 0;
        char input[64], actual[64];
        int pass;
        int status = calculate(tests[i].a, tests[i].op, tests[i].b, &result);

        snprintf(input, sizeof(input), "%s %c %s", tests[i].a, tests[i].op, tests[i].b);

        if (status == OK)                 snprintf(actual, sizeof(actual), "%.10g", result);
        else if (status == DIV_BY_ZERO)   snprintf(actual, sizeof(actual), "Can't divide by zero");
        else                              snprintf(actual, sizeof(actual), "Invalid input");

        if (status != tests[i].expected_status) {
            pass = 0;
        } else if (status == OK) {
            double diff = result - tests[i].expected_result;
            if (diff < 0) diff = -diff;
            pass = (diff < 0.000000001);
        } else {
            pass = 1;
        }

        if (pass) passed++;
        printf("%-8s %-22s %-24s %s\n", tests[i].id, input, actual, pass ? "Pass" : "Fail");
    }

    printf("--------------------------------------------------------------\n");
    printf("Total: %d   Pass: %d   Fail: %d\n", total, passed, total - passed);
    return 0;
}
