#include "da.h"
#include <ctype.h>
#include <string.h>

typedef enum {
  RAW_TOK_ID = 256,
  RAW_TOK_NUM_LIT,
  RAW_TOK_CHAR_LIT,
  RAW_TOK_STR_LIT,
  RAW_TOK_ARROW,
  RAW_TOK_INC,
  RAW_TOK_DEC,
  RAW_TOK_OR,
  RAW_TOK_AND,
  RAW_TOK_EQ,
  RAW_TOK_NEQ,
  RAW_TOK_GEQ,
  RAW_TOK_LEQ,
  RAW_TOK_SHR,
  RAW_TOK_SHL,
  RAW_TOK_ADDEQ,
  RAW_TOK_SUBEQ,
  RAW_TOK_MULEQ,
  RAW_TOK_DIVEQ,
  RAW_TOK_MODEQ,
  RAW_TOK_ANDEQ,
  RAW_TOK_OREQ,
  RAW_TOK_XOREQ,
  RAW_TOK_SHREQ,
  RAW_TOK_SHLEQ,
} RawTokenType;

typedef struct {
  RawTokenType type;
  char *items;
  int length;
  int capacity;
} RawToken;

typedef struct {
  int length;
  int capacity;
  RawToken *items;
} RawTokenStream;

RawTokenStream tokenize(char *file, int length) {
  RawTokenStream tok_stream = {0};
  int index = 0;
  RawToken tok = {0};

  for (int index = 0; index < length; index++) {
    const char c = file[index];
    if (tok.length == 0) {
      if (isspace(c))
        continue;

      if(c == '"'){
        da_append(&tok, c);
        tok.type = RAW_TOK_STR_LIT;
        continue;
      }
      if(c == '\''){
        da_append(&tok, c);
        tok.type = RAW_TOK_CHAR_LIT;
        continue;
      }

      if (strchr("[](){};,:?~", c)) {
        tok.type = c;
        da_append(&tok, c);
        goto END_TOKEN;
      }

      if (isalpha(c)) {
        da_append(&tok, c);
        tok.type = RAW_TOK_ID;
        continue;
      }
      if (isdigit(c)) {
        da_append(&tok, c);
        tok.type = RAW_TOK_NUM_LIT;
        continue;
      }

      da_append(&tok, c);
      tok.type = c;
      continue;

    } else { //length != 0
      if (isspace(c))
        goto END_TOKEN;

      if(tok.type == '.' && isdigit(c)){
        da_append(&tok, c);
        tok.type = RAW_TOK_NUM_LIT;
        continue;
      }

      if(tok.type == RAW_TOK_NUM_LIT && (isxdigit(c) || strchr("xXFLfluUeEpP", c))){
        da_append(&tok, c);
        continue;
      }
      if(tok.type == RAW_TOK_STR_LIT){
        if(c == '"' && file[index-1] != '\\' ){
          da_append(&tok, c);
          goto END_TOKEN;
        }else{
            da_append(&tok, c);
            continue;
        }
      }
      if(tok.type == RAW_TOK_CHAR_LIT){
        if(c == '\'' && file[index-1] != '\\' ){
          da_append(&tok, c);
          goto END_TOKEN;
        }else{
            da_append(&tok, c);
            continue;
        }
      }

      if (tok.type == RAW_TOK_ID && (isalpha(c) || isdigit(c) || c == '_')) {
        da_append(&tok, c);
        continue;
      }

      if (c == '<' && tok.type == '<'){
        da_append(&tok, c);
        tok.type = RAW_TOK_SHL;
        continue;
      }
      if (c == '>' && tok.type == '>'){
        da_append(&tok, c);
        tok.type = RAW_TOK_SHR;
        continue;
      }
      if (c == '>' && tok.type == '-'){
        da_append(&tok, c);
        tok.type = RAW_TOK_ARROW;
        goto END_TOKEN;
      }
      if (tok.type == '-' && c == '-') {
          da_append(&tok, c);
          tok.type = RAW_TOK_DEC;
          goto END_TOKEN;
      }
      if (tok.type == '+' && c == '+') {
          da_append(&tok, c);
          tok.type = RAW_TOK_INC;
          goto END_TOKEN;
      }
      if (tok.type == '&' && c == '&') {
          da_append(&tok, c);
          tok.type = RAW_TOK_AND;
          goto END_TOKEN;
      }
      if (tok.type == '|' && c == '|') {
          da_append(&tok, c);
          tok.type = RAW_TOK_OR;
          goto END_TOKEN;
      }



      if (c == '=') {
        if(tok.type == '='){
          da_append(&tok, c);
          tok.type = RAW_TOK_EQ;
          goto END_TOKEN;
        }
        if(tok.type == '+'){
          da_append(&tok, c);
          tok.type = RAW_TOK_ADDEQ;
          goto END_TOKEN;
        }
        if(tok.type == '-'){
          da_append(&tok, c);
          tok.type = RAW_TOK_SUBEQ;
          goto END_TOKEN;
        }
        if(tok.type == '*'){
          da_append(&tok, c);
          tok.type = RAW_TOK_MULEQ;
          goto END_TOKEN;
        }
        if(tok.type == '/'){
          da_append(&tok, c);
          tok.type = RAW_TOK_DIVEQ;
          goto END_TOKEN;
        }
        if(tok.type == '&'){
          da_append(&tok, c);
          tok.type = RAW_TOK_ANDEQ;
          goto END_TOKEN;
        }
        if(tok.type == '|'){
          da_append(&tok, c);
          tok.type = RAW_TOK_OREQ;
          goto END_TOKEN;
        }
        if(tok.type == '^'){
          da_append(&tok, c);
          tok.type = RAW_TOK_XOREQ;
          goto END_TOKEN;
        }
        if(tok.type == '!'){
          da_append(&tok, c);
          tok.type = RAW_TOK_NEQ;
          goto END_TOKEN;
        }
        if(tok.type == '%'){
          da_append(&tok, c);
          tok.type = RAW_TOK_MODEQ;
          goto END_TOKEN;
        }
        if(tok.type == '>'){
          da_append(&tok, c);
          tok.type = RAW_TOK_GEQ;
          goto END_TOKEN;
        }
        if(tok.type == '<'){
          da_append(&tok, c);
          tok.type = RAW_TOK_LEQ;
          goto END_TOKEN;
        }
        if(tok.type == RAW_TOK_SHR){
          da_append(&tok, c);
          tok.type = RAW_TOK_SHREQ;
          goto END_TOKEN;
        }
        if(tok.type == RAW_TOK_SHL){
          da_append(&tok, c);
          tok.type = RAW_TOK_SHLEQ;
          goto END_TOKEN;
        }
      }
      //else
      index--;
      goto END_TOKEN;
    }

  END_TOKEN:
    da_append(&tok_stream, tok);
    tok = (RawToken){0};
  }

  return tok_stream;
}
