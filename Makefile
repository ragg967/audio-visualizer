default:
	mkdir -p build && clang -g -Og -Wall -Wextra -Wpedantic -Wformat=2 \
	-Wno-unused-parameter -Wshadow -Wwrite-strings \
	-Wstrict-prototypes -Wold-style-definition -Wredundant-decls -Wnested-externs \
	-Wmissing-include-dirs -fstack-protector-strong -D_FORTIFY_SOURCE=2 \
	-std=c18 -I includes/raylib/src -I includes/raygui/src src/main.c -o build/main \
	-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

release:
	mkdir -p build && gcc -O3 -DNDEBUG -march=native -mtune=native -flto \
	-ffast-math -funroll-loops -fprefetch-loop-arrays \
	-fomit-frame-pointer -pipe -std=c18 -I includes/raylib/src -I includes/raygui/src src/main.c -o build/main \
	-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

compile_commands:
	bear -- make clean
	bear -- make

clean:
	rm -rf build/*
