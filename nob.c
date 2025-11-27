#include "serce.h"
#define NOB_IMPLEMENTATION
#include "nob.h"

int main(int argc, char** argv){
  NOB_GO_REBUILD_URSELF(argc, argv);
  Nob_Cmd cmd = {0};
  nob_cc(&cmd);
  //nob_cc_flags(&cmd);
  nob_cmd_append(&cmd, "-lclang");
  nob_cc_output(&cmd, "main");
  nob_cc_inputs(&cmd, "main.c");


  serce("serce_out.h");
  nob_cc_inputs(&cmd, "serce_out.h");

  nob_cmd_run_opt(&cmd, (Nob_Cmd_Opt){0});
}
