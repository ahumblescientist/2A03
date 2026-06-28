#include "CPU.hpp"


void fetch() {
	instruction = bus.read(this->PC);
}

typedef enum {
	INDEXED_ZX, INDEXED_ZY, INDEXED_AX, INDEXED_AY, INDEXED_IX, INDEXED_IY,
	ACC, IMM, ZPAGE, ABS, REL, INDIRECT,
} Mode;

void CPU::execute() {
	switch(instruction) {
		case 0x00: BRK(); break;
		case 0x01: ORA(); break;
		case 0x02: STP(); break;
		case 0x03: SLO(); break;

	}
}
