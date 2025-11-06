ASM=nasm
ASFLAGS=-fmacho64
LD=clang
LDFLAGS=-arch x86_64

all: atm
atm: atm.o
	$(LD) $(LDFLAGS) -o atm atm.o
atm.o: atm.asm
	$(ASM) $(ASFLAGS) -o atm.o atm.asm
clean:
	rm -f atm atm.o