#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include "lexer.h"

static const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue", 
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof","struct"
};

static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

static FILE *sourceFile = NULL;
static int currentChar;

static int curlyBraceCount=0;
static int parenthesisCount=0;

static int lineNumber=1;

static int squareOpenLine=-1;
static int squareOpen=0;


void initializeLexer(const char *filename)
{
    sourceFile = fopen(filename,"r");
    if(sourceFile == NULL)
    {
        printf("Error:Cannot open file %s\n",filename);
        exit(1);
    }
    currentChar = fgetc(sourceFile);
}

int isKeyword(const char *str)
{
    for(int i=0;i<MAX_KEYWORDS;i++)
    {
        if(strcmp(str,keywords[i]) == 0)
        return 1;
    }
    return 0;
}

int isOperator(const char *str)
{
    if(strlen(str)!=1)
    return 0;

    if(strchr(operators, str[0])!=NULL)
    return 1;

    return 0;
}

int isSpecialCharacter(char ch)
{
    if(strchr(specialCharacters,ch)!=NULL)
    return 1;

    return 0;
}

int isConstant(const char *str)
{
    int i;
    for(i=0; str[i]!='\0';i++)
    {
        if(!isdigit(str[i]))
        return 0;
    }
    return 1;
}

int isIdentifier(const char *str)
{
    int i;
    if(!(isalpha(str[0]) || str[0] == '_'))
    return 0;

    for(i=1; str[i]!='\0';i++)
    {
        if(!(isalnum(str[i]) || str[i] == '_'))
        return 0;
    }
    return 1;
}

void categorizeToken(Token *token)
{
    if(isKeyword(token->lexeme))
    token->type = KEYWORD;

    else if(isConstant(token->lexeme) ||
        strncmp(token->lexeme,"0x",2)==0 ||
        strncmp(token->lexeme,"0X",2)==0 ||
        strncmp(token->lexeme,"0b",2)==0 ||
        strncmp(token->lexeme,"0B",2)==0)
{
    token->type = CONSTANT;
}

    else if(isIdentifier(token->lexeme))
    token->type = IDENTIFIER;

    else if(isOperator(token->lexeme))
    token->type = OPERATOR;

    else if(strlen(token->lexeme)==1 && isSpecialCharacter(token->lexeme[0]))
    token->type = SPECIAL_CHARACTER;

    else
    token->type = UNKNOWN;
}
Token getNextToken()
{
    Token token;
    int index=0;

    token.type=UNKNOWN;
    token.lexeme[0]='\0';

    while(currentChar != EOF && isspace(currentChar))
    {
        if(currentChar=='\n')
        lineNumber++;

        currentChar = fgetc(sourceFile);
    }
    if(currentChar == EOF)
    {
        if(curlyBraceCount != 0)
        {
           printf("\nERROR : Curly braces are not balanced.\n");
           
        }

        if(parenthesisCount != 0)
        {
           printf("\nERROR : Parenthesis are not balanced.\n");
        }
        token.type=UNKNOWN;
         return token;
    }

   
    if(isalpha(currentChar) || currentChar == '_')
    {
       while(isalnum(currentChar)||currentChar == '_')
       {
        token.lexeme[index++]=currentChar;
        currentChar=fgetc(sourceFile);
       }
       token.lexeme[index] = '\0';
       categorizeToken(&token);
       return token;
    }
       
    if(isdigit(currentChar))
    {
        while(isalnum(currentChar) || currentChar=='_' || currentChar=='x' || currentChar=='X' || currentChar=='b'|| currentChar=='B')
        {
            token.lexeme[index++]=currentChar;
            currentChar=fgetc(sourceFile);
        }
        token.lexeme[index]='\0';

    if(strncmp(token.lexeme,"0b",2)==0 || strncmp(token.lexeme,"0B",2)==0)
   {
    for(int i=2; token.lexeme[i]!='\0'; i++)
    {
        if(token.lexeme[i]!='0' && token.lexeme[i]!='1')
        {
            printf("\nERROR : Invalid Binary Number \"%s\"\n", token.lexeme);
            return getNextToken();
        }
    }
}
else if(strncmp(token.lexeme,"0x",2)==0 || strncmp(token.lexeme,"0X",2)==0)
{
    for(int i=2; token.lexeme[i]!='\0'; i++)
    {
        if(!isxdigit(token.lexeme[i]))
        {
            printf("\nERROR : Invalid Hexadecimal Number \"%s\"\n", token.lexeme);
            return getNextToken();
        }
    }
}
else if(token.lexeme[0]=='0' && strlen(token.lexeme)>1)
{
    for(int i=1; token.lexeme[i]!='\0'; i++)
    {
        if(token.lexeme[i]<'0' || token.lexeme[i]>'7')
        {
            printf("\nERROR : Invalid Octal Number \"%s\"\n", token.lexeme);
            return getNextToken();
        }
    }
}
else
{
    int hasAlpha = 0;

    for(int i = 0; token.lexeme[i] != '\0'; i++)
    {
        if(isalpha(token.lexeme[i]) || token.lexeme[i] == '_')
        {
            hasAlpha = 1;
            break;
        }
    }

    if(hasAlpha)
    {
        int digitCount = 0;

        while(isdigit(token.lexeme[digitCount]))
            digitCount++;

        if(digitCount == 1)
        {
            printf("\nERROR : Invalid Identifier \"%s\"\n", token.lexeme);
            printf("Variable names cannot start with a digit.\n");
        }
        else
        {
            printf("\nERROR : Invalid Decimal Number \"%s\"\n", token.lexeme);
        }

        return getNextToken();
    }
}
            categorizeToken(&token);
            return token;
    
        }
    if(strchr(operators,currentChar)!=NULL)
    {
        token.lexeme[0]=currentChar;
        token.lexeme[1]='\0';

        currentChar=fgetc(sourceFile);
        categorizeToken(&token);
        return token;
    }
    if(isSpecialCharacter(currentChar))
    {
        token.lexeme[0]=currentChar;
        token.lexeme[1]='\0';

        if(currentChar=='{')
        curlyBraceCount++;

        else if(currentChar=='}')
        curlyBraceCount--;

        else if(currentChar=='(')
        parenthesisCount++;

        else if(currentChar==')')
        parenthesisCount--;

        else if(currentChar=='[')
        {
            squareOpen=1;
            squareOpenLine=lineNumber;
        }
        else if(currentChar==']')
        {
           if(squareOpen && squareOpenLine != lineNumber)
           {
            printf("\nERROR : Square brackets '[' and ']' should be on the same line.\n");
           }
           squareOpen=0;
        }
        currentChar=fgetc(sourceFile);
        categorizeToken(&token);
        return token;
    }

    token.lexeme[0]=currentChar;
    token.lexeme[1]='\0';

    currentChar=fgetc(sourceFile);
    
    token.type=UNKNOWN;
    return token;
}

