#include "nob.h"
#include <clang-c/Index.h>
#include <stdio.h>
#include <string.h>
#define CYN_IMPLEMENTATION
#include "cyn.h"

#define print(format, ...) __VA_OPT__(_print(__VA_ARGS__))
#define _print(arg, ...) (void*)arg __VA_OPT__(;print_(__VA_ARGS__))


int run_print_preprocessor(char *output_file) { 
  Cyn cyn = {0};

  cyn_load_file(&cyn, "./main.c");

  cyn_set_target(&cyn, CYN_TARGET_MACRO, "print", true);
  Cyn_Token match = {0};
  while(cyn_find(&cyn, &match)){
    Cyn_Token* tokens = nullptr;
    unsigned int num_tokens = 0;
    if(cyn_macro_get_lexer_tokens(&cyn, match, &tokens, &num_tokens) == false){
      printf("invalid print invocation at ...\n");
      return 1;
    }
    Nob_String_Builder sb = {0}; 
    unsigned int prev_point = 0;

    char* format_string = tokens[0].string;
    unsigned int format_len = strlen(format_string);

    nob_sb_append_cstr(&sb, "printf(\"");
    for(int i = 0; i < format_len; i++){
      if(format_string[i] != '{') continue;
      if(i != 0 && format_string[i-1] == '\\') continue;
      nob_sb_append_buf(&sb, format_string+prev_point, i-prev_point);
      i++;
      prev_point = i;
      for(; i < format_len; i++){
        if(format_string[i] == '}') break;
      }
      if(i == format_len){
        printf("unclosed formater at ...\n");
        return 1;
      }
      if(i == prev_point){//query_from_args
        printf("queried from args\n");
      }else{//inplace
        printf("inplace %*.s\n", i-prev_point, format_string+prev_point);
      }
    }

  }
  
  return 0; 
}
