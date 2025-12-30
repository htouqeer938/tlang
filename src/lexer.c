#include "lexer.h"
#include <ctype.h>
#include <string.h>

static char peek(Lexer *lx)
{
      if (lx->pos >= lx->len)
            return '\0';
      return lx->src[lx->pos];
}

static char advance(Lexer *lx)
{
      char c = peek(lx);
      if (c == '\0')
            return c;

      lx->pos++;
      if (c == '\n')
      {
            lx->line++;
            lx->col = 1;
      }
      else
      {
            lx->col++;
      }
      return c;
}

static void skip_ws_and_comments(Lexer *lx)
{
      for (;;)
      {
            char c = peek(lx);

            // whitespace
            while (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            {
                  advance(lx);
                  c = peek(lx);
            }

            // single-line comment: //
            if (c == '/' && lx->pos + 1 < lx->len && lx->src[lx->pos + 1] == '/')
            {
                  while (peek(lx) != '\0' && peek(lx) != '\n')
                        advance(lx);
                  continue; // then re-skip whitespace
            }

            break;
      }
}

static Token make_token(Lexer *lx, TokenKind kind, const char *start, size_t len, int line, int col)
{
      Token t;
      t.kind = kind;
      t.start = start;
      t.len = len;
      t.line = line;
      t.col = col;
      t.int_value = 0;
      return t;
}

static int is_ident_start(char c)
{
      return (c == '_') || isalpha((unsigned char)c);
}

static int is_ident_char(char c)
{
      return (c == '_') || isalnum((unsigned char)c);
}

static TokenKind keyword_or_ident(const char *s, size_t n)
{
      // Keywords
      if (n == 3 && strncmp(s, "let", 3) == 0)
            return TOK_LET;
      if (n == 2 && strncmp(s, "fn", 2) == 0)
            return TOK_FN;
      if (n == 6 && strncmp(s, "return", 6) == 0)
            return TOK_RETURN;

      // Type keywords
      if (n == 3 && strncmp(s, "int", 3) == 0)
            return TOK_INT;
      if (n == 4 && strncmp(s, "bool", 4) == 0)
            return TOK_BOOL;
      if (n == 6 && strncmp(s, "string", 6) == 0)
            return TOK_STRING;

      return TOK_IDENT;
}

void lexer_init(Lexer *lx, const char *src, size_t len)
{
      lx->src = src;
      lx->len = len;
      lx->pos = 0;
      lx->line = 1;
      lx->col = 1;
}

Token lexer_next(Lexer *lx)
{
      skip_ws_and_comments(lx);

      int line = lx->line;
      int col = lx->col;

      const char *start = lx->src + lx->pos;
      char c = peek(lx);

      if (c == '\0')
      {
            return make_token(lx, TOK_EOF, start, 0, line, col);
      }

      // identifiers / keywords
      if (is_ident_start(c))
      {
            advance(lx);
            while (is_ident_char(peek(lx)))
                  advance(lx);
            size_t n = (size_t)((lx->src + lx->pos) - start);
            TokenKind k = keyword_or_ident(start, n);
            return make_token(lx, k, start, n, line, col);
      }

      // integer literal
      if (isdigit((unsigned char)c))
      {
            advance(lx);
            while (isdigit((unsigned char)peek(lx)))
                  advance(lx);
            size_t n = (size_t)((lx->src + lx->pos) - start);
            Token t = make_token(lx, TOK_INT_LIT, start, n, line, col);

            long val = 0;
            for (size_t i = 0; i < n; i++)
            {
                  val = val * 10 + (start[i] - '0');
            }
            t.int_value = val;
            return t;
      }

      // single / multi-char tokens
      char first = advance(lx);

      // handle -> (arrow)
      if (first == '-' && peek(lx) == '>')
      {
            advance(lx);
            return make_token(lx, TOK_ARROW, start, 2, line, col);
      }

      switch (first)
      {
      case ':':
            return make_token(lx, TOK_COLON, start, 1, line, col);
      case ';':
            return make_token(lx, TOK_SEMI, start, 1, line, col);
      case ',':
            return make_token(lx, TOK_COMMA, start, 1, line, col);
      case '=':
            return make_token(lx, TOK_ASSIGN, start, 1, line, col);
      case '(':
            return make_token(lx, TOK_LPAREN, start, 1, line, col);
      case ')':
            return make_token(lx, TOK_RPAREN, start, 1, line, col);
      case '{':
            return make_token(lx, TOK_LBRACE, start, 1, line, col);
      case '}':
            return make_token(lx, TOK_RBRACE, start, 1, line, col);
      case '+':
            return make_token(lx, TOK_PLUS, start, 1, line, col);
      case '-':
            return make_token(lx, TOK_MINUS, start, 1, line, col);
      case '*':
            return make_token(lx, TOK_STAR, start, 1, line, col);
      case '/':
            return make_token(lx, TOK_SLASH, start, 1, line, col);
      case '>':
            return make_token(lx, TOK_GT, start, 1, line, col);
      default:
            break;
      }

      // unknown character -> return as identifier-like token for now (later: error token)
      return make_token(lx, TOK_IDENT, start, 1, line, col);
}

const char *token_kind_name(TokenKind k)
{
      switch (k)
      {
      case TOK_EOF:
            return "EOF";
      case TOK_IDENT:
            return "IDENT";
      case TOK_INT_LIT:
            return "INT_LIT";
      case TOK_LET:
            return "LET";
      case TOK_FN:
            return "FN";
      case TOK_RETURN:
            return "RETURN";
      case TOK_INT:
            return "INT";
      case TOK_BOOL:
            return "BOOL";
      case TOK_STRING:
            return "STRING";
      case TOK_COLON:
            return "COLON";
      case TOK_SEMI:
            return "SEMI";
      case TOK_ASSIGN:
            return "ASSIGN";
      case TOK_LPAREN:
            return "LPAREN";
      case TOK_RPAREN:
            return "RPAREN";
      case TOK_LBRACE:
            return "LBRACE";
      case TOK_RBRACE:
            return "RBRACE";
      case TOK_PLUS:
            return "PLUS";
      case TOK_MINUS:
            return "MINUS";
      case TOK_STAR:
            return "STAR";
      case TOK_SLASH:
            return "SLASH";
      case TOK_COMMA:
            return "COMMA";
      case TOK_GT:
            return "GT";
      case TOK_ARROW:
            return "ARROW";
      default:
            return "UNKNOWN";
      }
}
