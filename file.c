
#define derive(...)

derive(Serialize(rename_all = "camelcase"))
struct foo{
  int bar;
  int* bar_pointer;
};
