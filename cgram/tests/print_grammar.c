#include <stdio.h>
#include "tok.h"
#include "error.h"
#include "gram.h"
#include "utils.h"

void print_grammar(void)
{
        int i;
	char *sym_name;

	sym2text(&sym_name, START_SYMBOL);
	printf("\n%%start %s\n%%%%\n\n", sym_name);
        for (i = 0; i < N_G_SYM; i++) {
                int j = 0;
                short **rules = rules_table[i];
		sym2text(&sym_name, i + FIRST_GRAM_SYMB);
		if (NULL == sym_name) {
			error("Unknown symb for %d\n", i);
		}
                if (NULL == rules) {
                        error("rule %d is undefined\n", i);
                }
                printf("%s\n\t:", sym_name);
                while (NULL != rules[j]) {
                        int k = 0;
                        while (NULL_TOK != rules[j][k]) {
                                if (rules[j][k] < 0) {
                                        error("negative sym %d in rule %d for g_sym %d\n",
                                                        k, j, i);
                                }
				sym2text(&sym_name, rules[j][k]);
				if (NULL == sym_name) {
					error("Unknown symb for %d\n", rules[j][k]);
				}
                                printf(" %s", sym_name);
                                k++;
                        }
                        j++;
                        if (NULL != rules[j])
				printf("\n\t|");
			else
				printf("\n\t;\n\n");
                }
        }
	printf("%%%%\n");
}

int main(void)
{
	init_rules();
        print_grammar();
	return 0;
}
