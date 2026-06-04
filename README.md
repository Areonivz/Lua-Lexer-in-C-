# Lua Lexer in C++

A lightweight, single-file lexical analyser (lexer) written in C++ that tokenizes a subset of the Lua programming language.

## Features

* **Keyword Detection**: Identifies core Lua keywords (`local`, `function`, `print`, `end`, `for`, `do`, `if`, `elseif`, `else`, `and`, `or`, `not`).
* **Literal Parsing**: Recognises string literals encased in double quotes (`"string"`) and numerical digits.
* **Operators & Symbols**: Parses basic mathematical symbols (`+`, `-`, `*`, `/`), assignments (`=`), and parenthetical brackets (`()`).
* **Identifiers**: Groups generic alphabetic text blocks into `TOKEN_SYMBOL` nodes.

## Supported Tokens

```cpp
TOKEN_LOCAL, TOKEN_FUNCTION, TOKEN_PRINT, TOKEN_END, TOKEN_FOR, TOKEN_DO,
TOKEN_IF, TOKEN_ELSEIF, TOKEN_ELSE, TOKEN_AND, TOKEN_OR, TOKEN_NOT,
TOKEN_OPEN_BRACK, TOKEN_CLOSE_BRACK, TOKEN_EQUALS,
TOKEN_PLUS, TOKEN_MINUS, TOKEN_STAR, TOKEN_SLASH,
TOKEN_SYMBOL, TOKEN_NUMBER, TOKEN_STRING, TOKEN_EOF
```
