run: main
	./main
main: lib main.c
	gcc ./main.c -o main -L./build_neco -lneco
lib: ./.NECO/core/*
	gcc -c ./.NECO/core/*.c && mv ./*.o ./build_neco/ && ar rcs ./build_neco/libneco.a ./build_neco/*.o
