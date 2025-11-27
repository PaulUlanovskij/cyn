#ifdef CYN_IMPLEMENTATION

typedef enum {
  CYN_LEXER_ID = 256,
  CYN_LEXER_NUM_LIT,
  CYN_LEXER_CHAR_LIT,
  CYN_LEXER_STR_LIT,
  CYN_LEXER_ARROW,
  CYN_LEXER_INC,
  CYN_LEXER_DEC,
  CYN_LEXER_OR,
  CYN_LEXER_AND,
  CYN_LEXER_EQ,
  CYN_LEXER_NEQ,
  CYN_LEXER_GEQ,
  CYN_LEXER_LEQ,
  CYN_LEXER_SHR,
  CYN_LEXER_SHL,
  CYN_LEXER_ADDEQ,
  CYN_LEXER_SUBEQ,
  CYN_LEXER_MULEQ,
  CYN_LEXER_DIVEQ,
  CYN_LEXER_MODEQ,
  CYN_LEXER_ANDEQ,
  CYN_LEXER_OREQ,
  CYN_LEXER_XOREQ,
  CYN_LEXER_SHREQ,
  CYN_LEXER_SHLEQ,
}Cyn_LexerTokenType;

typedef struct{
  Cyn_LexerTokenType type;
  char* string;
  int length;
}Cyn_LexerToken;

void cyn__token_append(Cyn_LexerToken *tok, int *capacity, char c){
  if(*capacity == 0){
    tok->string = malloc(16);
    *capacity = 16;
  }else if(tok->length == *capacity-1){
    tok->string = realloc(tok->string, *capacity*2);
    *capacity*=2;
  }
  tok->string[tok->length] = c;
  tok->length++;
  tok->string[tok->length] = '\0';
}

bool tokenize(char *source, int length, Cyn_LexerToken **tokens, unsigned int *num_tokens) {
  int tokens_capacity = 0;

  int index = 0;
  Cyn_LexerToken tok = {0};
  int tok_capacity = 0;

  for (int index = 0; index < length; index++) {
    const char c = source[index];
    if (tok.length == 0) {
      if (isspace(c))
        continue;

      if(c == '"'){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_STR_LIT;
        continue;
      }
      if(c == '\''){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_CHAR_LIT;
        continue;
      }

      if (strchr("[](){};,:?~", c)) {
        tok.type = c;
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        goto END_TOKEN;
      }

      if (isalpha(c)) {
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_ID;
        continue;
      }
      if (isdigit(c)) {
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_NUM_LIT;
        continue;
      }

      cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
      tok.type = c;
      continue;

    } else { //length != 0
      if (isspace(c))
        goto END_TOKEN;

      if(tok.type == '.' && isdigit(c)){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_NUM_LIT;
        continue;
      }

      if(tok.type == CYN_LEXER_NUM_LIT && (isxdigit(c) || strchr("xXFLfluUeEpP", c))){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        continue;
      }
      if(tok.type == CYN_LEXER_STR_LIT){
        if(c == '"' && source[index-1] != '\\' ){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          goto END_TOKEN;
        }else{
            cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
            continue;
        }
      }
      if(tok.type == CYN_LEXER_CHAR_LIT){
        if(c == '\'' && source[index-1] != '\\' ){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          goto END_TOKEN;
        }else{
            cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
            continue;
        }
      }

      if (tok.type == CYN_LEXER_ID && (isalpha(c) || isdigit(c) || c == '_')) {
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        continue;
      }

      if (c == '<' && tok.type == '<'){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_SHL;
        continue;
      }
      if (c == '>' && tok.type == '>'){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_SHR;
        continue;
      }
      if (c == '>' && tok.type == '-'){
        cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
        tok.type = CYN_LEXER_ARROW;
        goto END_TOKEN;
      }
      if (tok.type == '-' && c == '-') {
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_DEC;
          goto END_TOKEN;
      }
      if (tok.type == '+' && c == '+') {
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_INC;
          goto END_TOKEN;
      }
      if (tok.type == '&' && c == '&') {
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_AND;
          goto END_TOKEN;
      }
      if (tok.type == '|' && c == '|') {
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_OR;
          goto END_TOKEN;
      }



      if (c == '=') {
        if(tok.type == '='){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_EQ;
          goto END_TOKEN;
        }
        if(tok.type == '+'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_ADDEQ;
          goto END_TOKEN;
        }
        if(tok.type == '-'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_SUBEQ;
          goto END_TOKEN;
        }
        if(tok.type == '*'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_MULEQ;
          goto END_TOKEN;
        }
        if(tok.type == '/'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_DIVEQ;
          goto END_TOKEN;
        }
        if(tok.type == '&'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_ANDEQ;
          goto END_TOKEN;
        }
        if(tok.type == '|'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_OREQ;
          goto END_TOKEN;
        }
        if(tok.type == '^'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_XOREQ;
          goto END_TOKEN;
        }
        if(tok.type == '!'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_NEQ;
          goto END_TOKEN;
        }
        if(tok.type == '%'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_MODEQ;
          goto END_TOKEN;
        }
        if(tok.type == '>'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_GEQ;
          goto END_TOKEN;
        }
        if(tok.type == '<'){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_LEQ;
          goto END_TOKEN;
        }
        if(tok.type == CYN_LEXER_SHR){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_SHREQ;
          goto END_TOKEN;
        }
        if(tok.type == CYN_LEXER_SHL){
          cyn__token_append(&tok, cyn__token_append(&tok, tok_capacity, c);
          tok.type = CYN_LEXER_SHLEQ;
          goto END_TOKEN;
        }
      }
      //else
      index--;
      goto END_TOKEN;
    }

  END_TOKEN:
    if(tokens_capacity == 0){
      *tokens = calloc(sizeof(Cyn_LexerToken), 16);
      tokens_capacity = 16;
    }else if(*num_tokens == tokens_capacity){
      *tokens = realloc(*tokens, tokens_capacity * 2);
      tokens_capacity*=2;
    }
    *tokens[length] = tok;
    *num_tokens++;
    tok = (Cyn_LexerToken){0};
    tok_capacity = 0;
  }

  return *num_tokens > 0;
}
typedef enum {
  CXCursor_StructDecl = 2,
  CXCursor_UnionDecl = 3,
  CXCursor_EnumDecl = 5,
  CXCursor_FieldDecl = 6,
  CXCursor_EnumConstantDecl = 7,
  CXCursor_FunctionDecl = 8,
  CXCursor_VarDecl = 9,
  CXCursor_ParmDecl = 10,
  CXCursor_TypedefDecl = 20,

  /**
   * A reference to a type declaration.
   *
   * A type reference occurs anywhere where a type is named but not
   * declared. For example, given:
   *
   * \code
   * typedef unsigned size_type;
   * size_type size;
   * \endcode
   *
   * The typedef is a declaration of size_type (CXCursor_TypedefDecl),
   * while the type of the variable "size" is referenced. The cursor
   * referenced by the type of size is the typedef for size_type.
   */
  CXCursor_TypeRef = 43,
  /**
   * A reference to a member of a struct, union, or class that occurs in
   * some non-expression context, e.g., a designated initializer.
   */
  CXCursor_MemberRef = 47,
  /**
   * A reference to a labeled statement.
   *
   * This cursor kind is used to describe the jump to "start_over" in the
   * goto statement in the following example:
   *
   * \code
   *   start_over:
   *     ++counter;
   *
   *     goto start_over;
   * \endcode
   *
   * A label reference cursor refers to a label statement.
   */
  CXCursor_LabelRef = 48,

  /**
   * A reference to a variable that occurs in some non-expression
   * context, e.g., a C++ lambda capture list.
   */
  CXCursor_VariableRef = 50,


  /* Error conditions */
  CXCursor_InvalidFile = 70,
  CXCursor_NoDeclFound = 71,
  CXCursor_InvalidCode = 73,

  /* Expressions */

  /**
   * An expression that refers to some value declaration, such
   * as a function, variable, or enumerator.
   */
  CXCursor_DeclRefExpr = 101,

  /**
   * An expression that refers to a member of a struct, union, etc.
   */
  CXCursor_MemberRefExpr = 102,
  CXCursor_CallExpr = 103,
  CXCursor_BlockExpr = 105,
  CXCursor_IntegerLiteral = 106,
  CXCursor_FloatingLiteral = 107,
  CXCursor_ImaginaryLiteral = 108,
  CXCursor_StringLiteral = 109,
  CXCursor_CharacterLiteral = 110,

  /** This represents the unary-expression's (except sizeof and
   * alignof).
   */
  CXCursor_UnaryOperator = 112,

  /** [C99 6.5.2.1] Array Subscripting.
   */
  CXCursor_ArraySubscriptExpr = 113,

  /** A builtin binary operation expression such as "x + y" or
   * "x <= y".
   */
  CXCursor_BinaryOperator = 114,

  /** Compound assignment such as "+=".
   */
  CXCursor_CompoundAssignOperator = 115,

  /** The ?: ternary operator.
   */
  CXCursor_ConditionalOperator = 116,

  /** An explicit cast in C (C99 6.5.4) or a C-style cast in C++
   * (C++ [expr.cast]), which uses the syntax (Type)expr.
   *
   * For example: (int)f.
   */
  CXCursor_CStyleCastExpr = 117,

  /** [C99 6.5.2.5]
   */
  CXCursor_CompoundLiteralExpr = 118,

  /** Describes an C or C++ initializer list.
   */
  CXCursor_InitListExpr = 119,

  /** This is the GNU Statement Expression extension: ({int X=4; X;})
   */
  CXCursor_StmtExpr = 121,

  /** Represents a C11 generic selection.
   */
  CXCursor_GenericSelectionExpr = 122,

  /** A unary expression. (noexcept, sizeof, or other traits)
   */
  CXCursor_UnaryExpr = 136,

  /** Represents an @available(...) check.
   */
  CXCursor_ObjCAvailabilityCheckExpr = 148,

  /** A labelled statement in a function.
   *
   * This cursor kind is used to describe the "start_over:" label statement in
   * the following example:
   *
   * \code
   *   start_over:
   *     ++counter;
   * \endcode
   *
   */
  CXCursor_LabelStmt = 201,

  /** A group of statements like { stmt stmt }.
   *
   * This cursor kind is used to describe compound statements, e.g. function
   * bodies.
   */
  CXCursor_CompoundStmt = 202,
  CXCursor_CaseStmt = 203,
  CXCursor_DefaultStmt = 204,
  CXCursor_IfStmt = 205,
  CXCursor_SwitchStmt = 206,
  CXCursor_WhileStmt = 207,
  CXCursor_DoStmt = 208,
  CXCursor_ForStmt = 209,
  CXCursor_GotoStmt = 210,
  CXCursor_ContinueStmt = 212,
  CXCursor_BreakStmt = 213,
  CXCursor_ReturnStmt = 214,

  /** A GCC inline assembly statement extension.
   */
  CXCursor_GCCAsmStmt = 215,
  CXCursor_AsmStmt = CXCursor_GCCAsmStmt,

  /** A MS inline assembly statement extension.
   */
  CXCursor_MSAsmStmt = 229,

  /** Adaptor class for mixing declarations with statements and
   * expressions.
   */
  CXCursor_DeclStmt = 231,

   /** Windows Structured Exception Handling's leave statement.
   */
  CXCursor_SEHLeaveStmt = 247,

  /**
   * Cursor that represents the translation unit itself.
   *
   * The translation unit cursor exists primarily to act as the root
   * cursor for traversing the contents of a translation unit.
   */
  CXCursor_TranslationUnit = 350,

  /* Preprocessing */
  CXCursor_PreprocessingDirective = 500,
  CXCursor_MacroDefinition = 501,
  CXCursor_MacroExpansion = 502,
  CXCursor_InclusionDirective = 503,

  /**
   * A static_assert or _Static_assert node
   */
  CXCursor_StaticAssert = 602,
} Cyn_ParserTokenType;
typedef struct {
  char* string;
  int length;

  char* file_name;
  int file_line;
  int file_column;

  Cyn_ParserTokenType type;
} Cyn_ParserToken;
bool cyn_macro_get_unexpanded_tokens(Cyn *cyn, Cyn_LexerToken match, &tokens, &num_tokens) == false){


typedef struct {
  
} Cyn;
void cyn_load_file(Cyn *cyn, char* filename){
  
}
typedef enum {
  CYN_TARGET_MACRO
}Cyn_Target;
void cyn_set_target(Cyn *cyn, Cyn_Target target, char* target_spelling, bool do_recurse){

}

bool cyn_find(Cyn *cyn, Cyn_LexerToken *match){

}
bool cyn_peek_next_cursor(Cyn *cyn, Cyn_LexerToken *next){

}
bool cyn_macro_get_unexpanded_tokens(&cyn, match, &tokens, &num_tokens){

}
typedef struct {

} Cyn_Field;
bool cyn_get_struct_fields(Cyn *cyn, Cyn_LexerToken token, Cyn_LexerToken **fields, unsigned int *num_fields){

}



#endif //CYN_H
