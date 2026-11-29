#include<stdio.h>
#include "lexer.h"
int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        printf("Usage:%s <source file>\n", argv[0]);
        return 1;
    }
    initializeLexer( argv[1]);

    Token token;

    printf("----------------------\n");
    printf("Lexeme\t\t Token Type\n");
    printf("----------------------\n");
    
    while((token=getNextToken()).type != UNKNOWN)
    {
        switch(token.type)
        {
            case KEYWORD:
                         printf("%-20s %s\n","KEYWORD",token.lexeme);
                        break;
            case IDENTIFIER:
                         printf("%-20s %s\n","IDENTIFIER",token.lexeme);
                         break;
            case CONSTANT:
                         printf("%-20s %s\n","CONSTANT",token.lexeme);
                         break;
            case OPERATOR:
                         printf("%-20s %s\n","OPERATOR",token.lexeme);
                         break;
            case SPECIAL_CHARACTER:
                         printf("%-20s %s\n","SPECIAL_CHARACTER",token.lexeme);
                         break;
            default:
                         printf("%-20s %s\n","UNKNOWN",token.lexeme);
        }
    }
    return 0;
}