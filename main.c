#include "da.h"
#include "lexer.h"
#include "parse_check.h"
#include <clang-c/CXSourceLocation.h>
#include <clang-c/CXString.h>
#include <stdio.h>
#include <string.h>
#include <clang-c/Index.h>

char* get_source_from_range(CXTranslationUnit tu, CXSourceRange range)
{
    CXSourceLocation start_loc = clang_getRangeStart(range);
    CXSourceLocation end_loc = clang_getRangeEnd(range);
    
    CXFile file;
    unsigned start_offset, end_offset;
    
    clang_getFileLocation(start_loc, &file, NULL, NULL, &start_offset);
    clang_getFileLocation(end_loc, &file, NULL, NULL, &end_offset);
    
    const char* file_contents = clang_getFileContents(tu, file, NULL);
    if (!file_contents)
        return NULL;
    
    size_t length = end_offset - start_offset;
    char* result = (char*)malloc(length + 1);
    if (result) {
        strncpy(result, file_contents + start_offset, length);
        result[length] = '\0';
    }
    
    return result;
}

static enum CXChildVisitResult visit_cursor(
  CXCursor current_cursor,
  CXCursor parent,
  CXClientData client_data)
{
  CXSourceLocation loc = clang_getCursorLocation(current_cursor);
  if(clang_Location_isFromMainFile(loc) == false){
    return CXChildVisit_Continue;
  }

  CXType type = clang_getCursorType(current_cursor);
  CXString cursor_kind = clang_getCursorKindSpelling(current_cursor.kind);
  if(current_cursor.kind == CXCursor_MacroExpansion){
    CXSourceRange range= clang_getCursorExtent(current_cursor);
    CXTranslationUnit unit = clang_Cursor_getTranslationUnit(current_cursor);
    unsigned int num_tokens = 0;
    CXToken *tokens = nullptr;

    char* contents = get_source_from_range(unit, range);
    printf("contents: %s\n", contents);

    clang_tokenize(unit, range, &tokens, &num_tokens);
    printf("num_toks: %d | %p\n", num_tokens, tokens);

    for(int i = 0; i < num_tokens; i++){
      const CXToken tok = tokens[i];
      CXString token_string = clang_getTokenSpelling(unit, tok);
      CXTokenKind kind = clang_getTokenKind(tok);
      switch(kind){
        case CXToken_Punctuation:printf("Punctuation "); break;
        case CXToken_Keyword:printf("Keyword "); break;
        case CXToken_Identifier:printf("Identifier "); break;
        case CXToken_Literal:printf("Literal ");break;
        case CXToken_Comment: printf("Comment "); break;
      }
      *((int*)client_data) = 69420;
      printf(": %s\n", clang_getCString(token_string));
      clang_disposeString(token_string);
    }

    clang_disposeTokens(unit, tokens, num_tokens);
  }
  
  CXString cursor_spelling = clang_getCursorSpelling(current_cursor);
  printf("Visiting element %s : %s | %d\n", clang_getCString(cursor_kind), clang_getCString(cursor_spelling), *(int*)client_data); 

  clang_disposeString(cursor_kind);
  clang_disposeString(cursor_spelling);
  // Since clang_getCursorDisplayName allocates a new CXString, it must be freed.
  // This applies to all functions returning a CXString

  return CXChildVisit_Recurse;
}

typedef struct{
  char r;
  char g;
  char b;
  char a;
} Color;
int main(){
  Color color = {128, 115, 38, 42};
  printf("Hello World");
}

int premain(int argc, char* argv[argc]){
 
    CXIndex index = clang_createIndex(0, 0); //Create index
    CXTranslationUnit unit = clang_createTranslationUnitFromSourceFile(
      index,
      "file.c", 0, nullptr, 0, nullptr);

  if (unit == nullptr){
    printf("Unable to parse translation unit. Quitting.\n");
    return 0;
  }
  CXCursor cursor = clang_getTranslationUnitCursor(unit); //Obtain a cursor at the root of the translation unit

  int data = 0;
  // Later, in your code where you had the lambda:
  clang_visitChildren(
    cursor,           // Root cursor
    visit_cursor,     // CXCursorVisitor: a function pointer
    &data              // client_data
  );
}

int tokenizer(int argc, char* argv[argc]){
  if(argc < 2){
    printf("No file for tokenization was provided.\n");
    return -1;
  }
  FILE *file = fopen(argv[1], "rb");
  if (file == 0){
    printf("Failed to open file %s.\n", argv[1]);
    return -1;
  }

  fseek(file, 0, SEEK_END);
  const int size = ftell(file);
  fseek(file, 0, SEEK_SET);

  char* buffer = malloc(size);
  fread(buffer, size, size, file);

  fclose(file);

  RawTokenStream stream = tokenize(buffer, size);
  da_foreach(&stream, tok){
    if(tok->type < 256){
      printf("%c\n", tok->type);
    }else{
      char temp[1024] = {0};
      memcpy(temp, tok->items, tok->length);
      if(tok->type == RAW_TOK_ID && is_keyword(temp)){
        printf("%100s KEYWORD\n", temp);
      }else{
        printf("%s\n", temp);
      }
    }
  }
}
