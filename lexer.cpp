#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cctype>

const char* FILE_PATH = "main.lua";

enum TOKEN_KIND{
    TOKEN_EOF = 0,

    TOKEN_LOCAL,
    TOKEN_FUNCTION,
    TOKEN_PRINT,
    TOKEN_END,
    TOKEN_FOR,
    TOKEN_DO,

    TOKEN_IF,
    TOKEN_ELSEIF,
    TOKEN_ELSE,

    TOKEN_AND,
    TOKEN_OR,
    TOKEN_NOT,


    TOKEN_OPEN_BRACK,
    TOKEN_CLOSE_BRACK,
    TOKEN_EQUALS,

    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,

    TOKEN_SYMBOL,
    TOKEN_NUMBER,
    TOKEN_STRING
};


typedef struct {
    std::string value;
    TOKEN_KIND kind;
}Token;



typedef struct{
    std::string source;
    size_t source_len;
    char current;
    int index;

    std::vector<Token> token_list;
}Lexer;


void lexer_advance(Lexer* lexer){
    lexer->index += 1;

    if (lexer->index < lexer->source_len) {
        lexer->current = lexer->source[lexer->index];
    } else {
        lexer->current = '\0'; 
    }
}

void lexer_skip_whitespace(Lexer* lexer){
    while (lexer->index < lexer->source_len && 
          (lexer->current == ' ' || lexer->current == '\t' || lexer->current == '\n'))
    {
        lexer_advance(lexer);
    }    
}

char lexer_peek(Lexer* lexer, int offset){
    return lexer->source[lexer->index + offset];
}

void init_token(Token* token, TOKEN_KIND kind, std::string val){
    token->kind = kind;
    token->value = val;
}

int main(){

    std::ifstream readFile(FILE_PATH);
    std::stringstream buffer;

    buffer << readFile.rdbuf();

    Lexer lexer = {
        .source = buffer.str(),
        .index = 0,   
    };

    lexer.current = lexer.source[lexer.index];
    lexer.source_len = lexer.source.size();

    while (lexer.index < lexer.source_len && lexer.current != '\0')
    {
        lexer_skip_whitespace(&lexer);

        Token token;

        if (std::isalpha(lexer.current)){
            std::string word;
            while (lexer.index < lexer.source_len && std::isalpha(lexer.source[lexer.index]))
            {
                word += lexer.current;
                lexer_advance(&lexer);
            }

            if (word == "local"){
                token.kind = TOKEN_LOCAL; 
                token.value = "LOCAL";
            }else if (word == "print")
            {
                token.kind = TOKEN_PRINT;
                token.value = "PRINT";
            }else if (word == "function")
            {
                token.kind = TOKEN_FUNCTION;
                token.value = "FUNCTION";
            }else if (word == "for")
            {
                token.kind = TOKEN_FOR;
                token.value = "FOR";
            }else if (word == "do")
            {
                token.kind = TOKEN_DO;
                token.value = "DO";
            }else if (word == "end")
            {
                token.kind = TOKEN_END;
                token.value = "END";
            }else if(word == "if"){
                token.kind = TOKEN_IF;
                token.value = "IF";
            }else if(word == "elseif"){
                token.kind = TOKEN_ELSEIF;
                token.value = "ELSEIF";
            }else if(word == "else"){
                token.kind = TOKEN_ELSE;
                token.value = "ELSE";
            }else if(word == "and"){
                token.kind = TOKEN_AND;
                token.value = "AND";
            }else if(word == "or"){
                token.kind = TOKEN_OR;
                token.value = "OR";
            }else if(word == "not"){
                token.kind = TOKEN_NOT;
                token.value = "NOT";
            }else
            {
                token.kind = TOKEN_SYMBOL;
                token.value = word;
            }
        }else if(std::isdigit(lexer.current)){
            std::string number;
            while (lexer.index < lexer.source_len && std::isdigit(lexer.source[lexer.index]))
            {
                number += lexer.source[lexer.index];
                lexer_advance(&lexer);
            }

            token.kind = TOKEN_NUMBER;
            token.value = number;
        }else {
            switch (lexer.current){
                case '(' : {
                    token.kind = TOKEN_OPEN_BRACK;
                    token.value = "(";
                    lexer_advance(&lexer);
                    break;
                } 
                case ')' :   {
                    token.kind = TOKEN_CLOSE_BRACK;
                    token.value = ")";
                    lexer_advance(&lexer);
                    break;
                }
                case '=' :   {
                    token.kind = TOKEN_EQUALS;
                    token.value = "=";
                    lexer_advance(&lexer);
                    break;
                }

                case  '+': {
                    token.kind = TOKEN_PLUS;
                    token.value = "+";
                    lexer_advance(&lexer);
                    break;
                } 

                case  '-': {
                    token.kind = TOKEN_MINUS;
                    token.value = "-";
                    lexer_advance(&lexer);
                    break;
                } 

                case  '*': {
                    token.kind = TOKEN_STAR;
                    token.value = "*";
                    lexer_advance(&lexer);
                    break;
                }

                case  '/': {
                    token.kind = TOKEN_SLASH;
                    token.value = "/";
                    lexer_advance(&lexer);
                    break;
                } 

                case '"' : {
                    std::string str;
                    str += '"';
                    lexer_advance(&lexer);
                    while (lexer.index < lexer.source_len)
                    {
                        if (lexer.current == '"')
                        {
                            str += '"';
                            token.kind = TOKEN_STRING;
                            token.value = str;
                            lexer_advance(&lexer);
                            break;
                        }else{
                            str += lexer.current;
                           lexer_advance(&lexer);
                        }
                    }
                    break;
                }

                default: {
                    token.kind = TOKEN_EOF;
                    token.value = "\0";
                    lexer_advance(&lexer);
                    break;
                }
        }

        }
        lexer.token_list.push_back(token);
        std::cout << "Token: " << token.value << ", Type: " << token.kind << std::endl;
    }
    
}