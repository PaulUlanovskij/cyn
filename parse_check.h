#include <ctype.h>
#include <string.h>
typedef enum {
  TOKEN_KEYWORD,
  TOKEN_IDENTIFIER,
  TOKEN_CONSTANT,
  TOKEN_STRING_LITERAL,
  TOKEN_PUNCTUATOR
} TokenType;
typedef enum {
  PREPROCESSING_TOKEN_TYPE_HEADER_NAME,
  PREPROCESSING_TOKEN_TYPE_IDENTIFIER,
  PREPROCESSING_TOKEN_TYPE_PP_NUMBER,
  PREPROCESSING_TOKEN_TYPE_CHARACTER_CONSTANT,
  PREPROCESSING_TOKEN_TYPE_STRING_LITERAL,
  PREPROCESSING_TOKEN_TYPE_PUNCTUATOR,
  // PREPROCESSING_TOKEN_TYPE_CHAR, each non-white-space character that cannot
  // be one of the above
} PreprocessingTokenType;

const char *KEYWORDS[] = {
    "auto",      "break",    "case",     "char",   "const",   "continue",
    "default",   "do",       "double",   "else",   "enum",    "extern",
    "float",     "for",      "goto",     "if",     "inline",  "int",
    "long",      "register", "restrict", "return", "short",   "signed",
    "sizeof",    "static",   "struct",   "switch", "typedef", "union",
    "unsigned",  "void",     "volatile", "while",  "_Bool",   "_Complex",
    "_Imaginary"};

const char NONDIGIT[] = "_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char DIGIT[] = "0123456789";
const char NONZERODIGIT[] = "123456789";
const char OCTALDIGIT[] = "01234567";

#define LEN(x) (sizeof(x) / sizeof(*x))

char is_keyword(char *token_name) {
  for (int i = 0; i < LEN(KEYWORDS); i++) {
    if (strcmp(token_name, KEYWORDS[i]) == 0) {
      return 1;
    }
  }
  return 0;
}
char is_digit(char c) { return strchr(DIGIT, c) > 0; }
char is_non_digit(char c) { return strchr(NONDIGIT, c) > 0; }
char is_non_zero_digit(char c) { return strchr(NONZERODIGIT, c) > 0; }
char is_octal_digit(char c) { return strchr(OCTALDIGIT, c) > 0; }

char is_universal_character_name(char *piece, int length) {
  if (length < 6)
    return 0;
  if (piece[1] == 'u') {
    if (isxdigit(piece[2]) && isxdigit(piece[3]) && isxdigit(piece[4]) &&
        isxdigit(piece[5])) {
      return 6;
    }
  } else if (piece[1] == 'U') {
    if (length < 10)
      return 0;
    if (isxdigit(piece[2]) && isxdigit(piece[3]) && isxdigit(piece[4]) &&
        isxdigit(piece[5]) && isxdigit(piece[6]) && isxdigit(piece[7]) &&
        isxdigit(piece[9]) && isxdigit(piece[9])) {
      return 10;
    }
  }
  return 0;
}

char is_identifier(char *id, int len) {
  const int starts_with_ucn =
      id[0] == '\\' && is_universal_character_name(id + 1, len - 1);
  const int starts_with_non_digit = is_non_digit(id[0]);
  if ((starts_with_non_digit || starts_with_ucn) == 0) {
    return 0;
  }
  id += starts_with_ucn + starts_with_non_digit;
  len = len - starts_with_ucn - starts_with_non_digit;
  for (; len;) {
    const int starts_with_ucn =
        id[0] == '\\' && is_universal_character_name(id + 1, len - 1);
    const int starts_with_non_digit = is_non_digit(id[0]);
    const int starts_with_digit = is_digit(id[0]);

    if ((starts_with_non_digit || starts_with_ucn || starts_with_digit) == 0) {
      return 0;
    }

    id += starts_with_ucn + starts_with_non_digit + starts_with_digit;
    len = len - starts_with_ucn - starts_with_non_digit - starts_with_digit;
  }

  return 1;
}

typedef enum {
  CONSTANT_TYPE_NONE,
  CONSTANT_TYPE_INTEGER,
  CONSTANT_TYPE_FLOATING,
  CONSTANT_TYPE_ENUMERATION,
  CONSTANT_TYPE_CHARACTER
} ConstantType;

char is_unsigned_suffix(char s){
  return s == 'u' || s =='U';
}
char is_long_suffix(char s){
  return s == 'l' || s =='L';
}
char is_integer_suffix(char* s, int len) {
  switch(len) {
    case 0: return 1;
    case 1: return is_unsigned_suffix(s[0]) || is_long_suffix(s[0]);
    case 2: {
      if(s[0] == s[1]){
        if(is_long_suffix(s[0])) return 1;
      }else{
        if((is_unsigned_suffix(s[0]) && is_long_suffix(s[1])) ||
           (is_unsigned_suffix(s[1]) && is_long_suffix(s[0]))) return 1; 
      }
      return 0;
    }break;
    case 3: {
      if(is_unsigned_suffix(s[0])){
        return s[1] == s[2] && is_long_suffix(s[1]); 
      }else if (is_unsigned_suffix(s[2])){
        return s[0] == s[1] && is_long_suffix(s[1]); 
      }
      return 0;
    } break;
    default:
      return 0;
    }
}
char is_integer_constant(char *tok, int len) {
  if (tok[0] == '0') {
    if (len == 1) return 1;
    if(tok[1] == 'x' || tok[1] == 'X'){ //hex
      int i = 2;
      for (; i < len; i++) {
        if (isxdigit(tok[i]) == 0)
          break;
      }
      return is_integer_suffix(tok + i, len - i);
    }else{ //octal
      int i = 1;
      for (; i < len; i++) {
        if (is_octal_digit(tok[i]) == 0)
          break;
      }
      return is_integer_suffix(tok + i, len - i);
    }
  } else { //decimal
    if(is_digit(tok[0]) == 0) return 0;
    int i = 1;
      for (; i < len; i++) {
        if (is_digit(tok[i]) == 0)
          break;
      }
      return is_integer_suffix(tok + i, len - i);
  }
}

char is_float_suffix(char s){
  return s == 'l' || s =='L' || s =='f' || s =='F';
}
char is_exponent(char s){
  return s == 'e' || s =='E';
}
char is_binary_exponent(char s){
  return s == 'p' || s =='P';
}

char is_floating_constant(char *tok, int len) {
  if(tok[0] == '0' && (tok[1] == 'x' || tok[1] == 'X')){ //hex-float
    int i = 2;
    for(; i < len; i++){
      if(isxdigit(tok[i]) == 0) break;
    }
    if(i == 0 && is_exponent(tok[i])) return 0;
    if (tok[i] == '.'){
      for(i++; i < len; i++){
        if(isxdigit(tok[i]) == 0) break;
      }
      if(i == len) return 1;
    }
    if(is_binary_exponent(tok[i]) == 0) return 0;
    i++;
    if(i == len) return 0;
    if(tok[i] == '-' || tok[i] == '+') i++;
    if(i == len) return 0;
    const int prev_i = i;
    for(; i < len; i++){
      if(is_digit(tok[i]) == 0) break;
    }
    if(prev_i == i) return 0;

    if(i == len) return 1;
    return (len - i == 1) && is_float_suffix(tok[i]); 
  }else{ //decimal-float
    int i = 0;
    for(; i < len; i++){
      if(is_digit(tok[i]) == 0) break;
    }
    if(i == 0 && is_exponent(tok[i])) return 0;
    if (tok[i] == '.'){
      for(i++; i < len; i++){
        if(is_digit(tok[i]) == 0) break;
      }
      if(i == len) return 1;
      if(is_exponent(tok[i])){
        i++;
        if(i == len) return 0;
        if(tok[i] == '-' || tok[i] == '+') i++;
        if(i == len) return 0;
        const int prev_i = i;
        for(; i < len; i++){
          if(is_digit(tok[i]) == 0) break;
        }
        if(prev_i == i) return 0;
      }
      if(i == len) return 1;
      return (len - i == 1) && is_float_suffix(tok[i]);
    }
    if(is_exponent(tok[i]) == 0) return 0;
    i++;
    if(i == len) return 0;
    if(tok[i] == '-' || tok[i] == '+') i++;
    if(i == len) return 0;
    const int prev_i = i;
    for(; i < len; i++){
      if(is_digit(tok[i]) == 0) break;
    }
    if(prev_i == i) return 0;

    if(i == len) return 1;
    return (len - i == 1) && is_float_suffix(tok[i]);
  }
}
char is_character_constant(char *tok, int len) {

}

ConstantType is_constant(char *tok, int len) {
  if (is_integer_constant(tok, len))
    return CONSTANT_TYPE_INTEGER;
  else if (is_floating_constant(tok, len))
    return CONSTANT_TYPE_FLOATING;
  else if (is_identifier(tok, len))
    return CONSTANT_TYPE_ENUMERATION;
  else if (is_character_constant(tok, len))
    return CONSTANT_TYPE_CHARACTER;

  return CONSTANT_TYPE_NONE;
}
