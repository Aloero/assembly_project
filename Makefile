CFLAGS ?= -O2 -g

CFLAGS += -std=gnu99

CFLAGS += -Wall -Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal -Wabsolute-value

CFLAGS += -fsanitize=undefined -fsanitize-undefined-trap-on-error

CC += -m32 -no-pie -fno-pie

ASFLAGS = -f elf32

LDLIBS = -lm

.PHONY: all clean test

all: integral

integral: integral.c func.o
	$(CC) $(CFLAGS) -o $@ $< func.o $(LDLIBS)

integral-bisection: integral.c func.o
	$(CC) $(CFLAGS) -DBISECTION -o $@ $< func.o $(LDLIBS)

func.o: func.asm
	nasm $(ASFLAGS) -o $@ $<

test: integral
	./integral --test-root 1:2:1.7:2.0:0.001:1.793
	./integral --test-root 2:3:0.0:0.5:0.001:0.138
	./integral --test-root 1:3:-0.25:0.0:0.001:-0.203
	./integral --test-integral 1:-1.0:1.0:0.001:3.322
	./integral --test-integral 2:0.0:2.0:0.001:2.886
	./integral --test-integral 3:0.0:1.0:0.001:0.632

clean:
	rm -f integral func.o
