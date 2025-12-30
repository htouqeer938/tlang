#ifndef TLANG_LEXER_H
#define TLANG_LEXER_H

#include <stddef.h>

typedef enum
{
      TOK_EOF = 0,

      // literals / identifiers
      TOK_IDENT,
      TOK_INT_LIT,

      // keywords
      TOK_LET,
      TOK_FN,
      TOK_RETURN,
      TOK_INT,    // type keyword: int
      TOK_BOOL,   // type keyword: bool
      TOK_STRING, // type keyword: string

      // symbols
      TOK_COLON,  // :
      TOK_SEMI,   // ;
      TOK_COMMA,  // ,
      TOK_ASSIGN, // =
      TOK_LPAREN, // (
      TOK_RPAREN, // )
      TOK_LBRACE, // {
      TOK_RBRACE, // }

      // operators
      TOK_PLUS,  // +
      TOK_MINUS, // -
      TOK_STAR,  // *
      TOK_SLASH, // /
      TOK_GT,    // >
      TOK_ARROW, // ->
} TokenKind;

typedef struct
{
      TokenKind kind;
      const char *start; // points into source buffer
      size_t len;
      int line;
      int col;
      long int_value; // only valid when kind == TOK_INT_LIT
} Token;

typedef struct
{
      const char *src;
      size_t len;
      size_t pos;
      int line;
      int col;
} Lexer;

void lexer_init(Lexer *lx, const char *src, size_t len);
Token lexer_next(Lexer *lx);
const char *token_kind_name(TokenKind k);

#endif
