CC=gcc
CFLAGS=-Wall -Wextra -O2
all: disasm_tool
disasm_tool: disasm_tool.c
	$(CC) $(CFLAGS) -o disasm_tool disasm_tool.c
clean:
	rm -f disasm_tool *.txt
