#include <stdio.h>
#include "tok.h"
#include "error.h"
#include "gram.h"

void sym2text(char **txt, short sym)
{
	switch (sym) {
		case NULL_TOK: *txt = "NULL_TOK"; break;
		case IDENTIFIER: *txt = "IDENTIFIER"; break;
		case CONSTANT: *txt = "CONSTANT"; break;
		case STRING_LITERAL: *txt = "STRING_LITERAL"; break;
		case SIZEOF: *txt = "SIZEOF"; break;
		case PTR_OP: *txt = "PTR_OP"; break;
		case INC_OP: *txt = "INC_OP"; break;
		case DEC_OP: *txt = "DEC_OP"; break;
		case LEFT_OP: *txt = "LEFT_OP"; break;
		case RIGHT_OP: *txt = "RIGHT_OP"; break;
		case LE_OP: *txt = "LE_OP"; break;
		case GE_OP: *txt = "GE_OP"; break;
		case EQ_OP: *txt = "EQ_OP"; break;
		case NE_OP: *txt = "NE_OP"; break;
			  
		case AND_OP: *txt = "AND_OP"; break;
		case OR_OP: *txt = "OR_OP"; break;
			  
		case MUL_ASSIGN: *txt = "MUL_ASSIGN"; break;
		case DIV_ASSIGN: *txt = "DIV_ASSIGN"; break;
		case MOD_ASSIGN: *txt = "MOD_ASSIGN"; break;
		case ADD_ASSIGN: *txt = "ADD_ASSIGN"; break;
		case SUB_ASSIGN: *txt = "SUB_ASSIGN"; break;
		case LEFT_ASSIGN: *txt = "LEFT_ASSIGN"; break;
		case RIGHT_ASSIGN: *txt = "RIGHT_ASSIGN"; break;
		case AND_ASSIGN: *txt = "AND_ASSIGN"; break;
		case XOR_ASSIGN: *txt = "XOR_ASSIGN"; break;
		case OR_ASSIGN: *txt = "OR_ASSIGN"; break;

		case TYPE_NAME: *txt = "TYPE_NAME"; break;

		case TYPEDEF: *txt = "TYPEDEF"; break;
		case EXTERN: *txt = "EXTERN"; break;
		case STATIC: *txt = "STATIC"; break;
		case AUTO: *txt = "AUTO"; break;
		case REGISTER: *txt = "REGISTER"; break;
			     
		case CHAR: *txt = "CHAR"; break;
		case SHORT: *txt = "SHORT"; break;
		case INT: *txt = "INT"; break;
		case LONG: *txt = "LONG"; break;
		case SIGNED: *txt = "SIGNED"; break;
		case UNSIGNED: *txt = "UNSIGNED"; break;
		case FLOAT: *txt = "FLOAT"; break;
		case DOUBLE: *txt = "DOUBLE"; break;
			   
		case CONST: *txt = "CONST"; break;
		case VOLATILE: *txt = "VOLATILE"; break;
		case VOID: *txt = "VOID"; break;
			 
		case STRUCT: *txt = "STRUCT"; break;
		case UNION: *txt = "UNION"; break;
		case ENUM: *txt = "ENUM"; break;
		case ELLIPSIS: *txt = "ELLIPSIS"; break;
			     
		case CASE: *txt = "CASE"; break;
		case DEFAULT: *txt = "DEFAULT"; break;
		case IF: *txt = "IF"; break;
		case ELSE: *txt = "ELSE"; break;
		case SWITCH: *txt = "SWITCH"; break;
		case WHILE: *txt = "WHILE"; break;
		case DO: *txt = "DO"; break;
		case FOR: *txt = "FOR"; break;
			 
		case GOTO: *txt = "GOTO"; break;
		case CONTINUE: *txt = "CONTINUE"; break;
		case BREAK: *txt = "BREAK"; break;
		case RETURN: *txt = "RETURN"; break;
			   
		case LPAR: *txt = "'('"; break;
		case RPAR: *txt = "')'"; break;
			 
		case LSQ: *txt = "'['"; break;
		case RSQ: *txt = "']'"; break;
			
		case LBR: *txt = "'{'"; break;
		case RBR: *txt = "'}'"; break;
			
		case DOT: *txt = "'.'"; break;
		case COMMA: *txt = "','"; break;
		case SC: *txt = "';'"; break;
		
		case AMP: *txt = "'&'"; break;
		case AST: *txt = "'*'"; break;
		case PLUS: *txt = "'+'"; break;
		case MINUS: *txt = "'-'"; break;
		case TILDE: *txt = "'~'"; break;
		case EM: *txt = "'!'"; break;
		case QM: *txt = "'?'"; break;
		case COL: *txt = "':'"; break;
		case EQS: *txt = "'='"; break;
			
		case SLASH: *txt = "'/'"; break;
		case PERCENT: *txt = "'%'"; break;
		case LESS: *txt = "'<'"; break;
		case MORE: *txt = "'>'"; break;
		case XOR: *txt = "'^'"; break;
		case PIPE: *txt = "'|'"; break;
			 
		case G_PRIMARY_E: *txt = "primary_expression"; break;
		case G_POSTFIX_E: *txt = "postfix_expression"; break;
		case G_ARG_E_L: *txt = "argument_expression_list"; break;
		case G_UNARY_E: *txt = "unary_expression"; break;
		case G_UNARY_OP: *txt = "unary_operator"; break;
		case G_CAST_E: *txt = "cast_expression"; break;
		case G_MUL_E: *txt = "multiplicative_expression"; break;
		case G_ADD_E: *txt = "additive_expression"; break;
		case G_SHIFT_E: *txt = "shift_expression"; break;
		case G_REL_E: *txt = "relational_expression"; break;
		case G_EQ_E: *txt = "equality_expression"; break;
		case G_AND_E: *txt = "and_expression"; break;
		case G_XOR_E: *txt = "exclusive_or_expression"; break;
		case G_OR_E: *txt = "inclusive_or_expression"; break;
		case G_LAND_E: *txt = "logical_and_expression"; break;
		case G_LOR_E: *txt = "logical_or_expression"; break;
		case G_COND_E: *txt = "conditional_expression"; break;
		case G_ASGN_E: *txt = "assignment_expression"; break;
		case G_ASGN_OP: *txt = "assignment_operator"; break;
		case G_E: *txt = "expression"; break;
		case G_C_E: *txt = "constant_expression"; break;
		case G_DECLARATION: *txt = "declaration"; break;
		case G_DECLARATION_SPEC: *txt = "declaration_specifiers"; break;
		case G_INIT_DECLARATOR_L: *txt = "init_declarator_list"; break;
		case G_INIT_DECLARATOR: *txt = "init_declarator"; break;
		case G_SC_SPEC: *txt = "storage_class_specifier"; break;
		case G_TYPE_SPEC: *txt = "type_specifier"; break;
		case G_STR_OR_UNION_SPEC: *txt = "struct_or_union_specifier"; break;
		case G_STR_OR_UNION: *txt = "struct_or_union"; break;
		case G_STR_DECLARATION_L: *txt = "struct_declaration_list"; break;
		case G_STR_DECLARATION: *txt = "struct_declaration"; break;
		case G_SPEC_QUAL_L: *txt = "specifier_qualifier_list"; break;
		case G_STR_DECLARATOR_L: *txt = "struct_declarator_list"; break;
		case G_STR_DECLARATOR: *txt = "struct_declarator"; break;
		case G_ENUM_SPEC: *txt = "enum_specifier"; break;
		case G_ENUM_L: *txt = "enumerator_list"; break;
		case G_ENUM: *txt = "enumerator"; break;
		case G_TYPE_QUAL: *txt = "type_qualifier"; break;
		case G_DECLARATOR: *txt = "declarator"; break;
		case G_DIRECT_DECLARATOR: *txt = "direct_declarator"; break;
		case G_PTR: *txt = "pointer"; break;
		case G_TYPE_QUAL_L: *txt = "type_qualifier_list"; break;
		case G_PAR_TYPE_L: *txt = "parameter_type_list"; break;
		case G_PAR_L: *txt = "parameter_list"; break;
		case G_PAR_DECLARATION: *txt = "parameter_declaration"; break;
		case G_IDENT_L: *txt = "identifier_list"; break;
		case G_TYPE_NAME: *txt = "type_name"; break;
		case G_ABSTRACT_DECLARATOR: *txt = "abstract_declarator"; break;
		case G_DIRECT_ABSTRACT_DECLARATOR: *txt = "direct_abstract_declarator"; break;
		case G_INITIALIZER: *txt = "initializer"; break;
		case G_INITIALIZER_L: *txt = "initializer_list"; break;
		case G_STATEMENT: *txt = "statement"; break;
		case G_LAB_STATEMENT: *txt = "labeled_statement"; break;
		case G_COMPOUND_STATEMENT: *txt = "compound_statement"; break;
		case G_DECLARATION_L: *txt = "declaration_list"; break;
		case G_STATEMENT_L: *txt = "statement_list"; break;
		case G_E_STATEMENT: *txt = "expression_statement"; break;
		case G_SELECTION_STATEMENT: *txt = "selection_statement"; break;
		case G_ITER_STATEMENT: *txt = "iteration_statement"; break;
		case G_JMP_STATEMENT: *txt = "jump_statement"; break;
		case G_TRANSL_UNIT: *txt = "translation_unit"; break;
		case G_EXTERNAL_DECLARATION: *txt = "external_declaration"; break;
		case G_FUNC_DEFINITION: *txt = "function_definition"; break;

		default: *txt = NULL; break;
	}
}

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
			fprintf(stderr, "Unknown symb for %d\n", i);
			error("Abort.");
		}
                if (NULL == rules) {
                        fprintf(stderr, "rule %d is undefined\n", i);
                        error("Abort.");
                }
                printf("%s\n\t:", sym_name);
                while (NULL != rules[j]) {
                        int k = 0;
                        while (NULL_TOK != rules[j][k]) {
                                if (rules[j][k] < 0) {
                                        fprintf(stderr, "negative sym %d in rule %d for g_sym %d\n",
                                                        k, j, i);
                                        error("Abort.");
                                }
				sym2text(&sym_name, rules[j][k]);
				if (NULL == sym_name) {
					fprintf(stderr, "Unknown symb for %d\n", rules[j][k]);
					error("Abort.");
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
