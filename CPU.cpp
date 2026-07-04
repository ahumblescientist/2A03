#include "CPU.hpp"


uint8_t CPU::fetch() {
	return (instruction = bus.read(this->PC++));
}

uint8_t CPU::read(uint16_t address) {
	return bus.read(address);
}

void CPU::write(uint16_t address, uint8_t val) {
	bus.write(address, val);
}


void CPU::setZ(uint8_t val) {
	P.Z = (val == 0) ? 1 : 0;
}


void CPU::setN(uint8_t val) {
	P.N = val >> 7;
}

void CPU::setC(uint8_t val) {
	P.C = (val ? 1 : 0);
}

void CPU::setI(uint8_t val) {
	P.I = (val ? 1 : 0);
}

void CPU::setB(uint8_t val) {
	P.B = (val ? 1 : 0);
}

void CPU::push(uint8_t val) {
	write(S+0x0100, val);
	S--;
}

void CPU::BRK() {
	uint8_t prev = P.B;
	setI(1);
	setB(1);
	push(PC+2 >> 8);
	push(PC+2);
	push(P)
	setB(prev);
	PC = 0xFFFE;
	cycles += 7;
}

void CPU::ORA() {
	uint8_t arg = fetch();
	ll val = 0;
	switch(instruction) {
		case 0x01: {
			val = read(read((arg+X)%256) + (uint16_t)(read((arg+X+1) % 256)) * 256); 
			cycles += 6; 
			break;
		}
		case 0x05: {
			val = read(arg);
			cycles += 3;
			break;
		}
		case 0x09: {
			val = arg;
			cycles += 2;
			break;
		}
		case 0x0D: {
			uint16_t adr = (fetch() << 8) | arg;
			val = read(adr);
			cycles += 4;
		}
	}
	A |= val;
	setZ(A);
	setN(A);
}


void CPU::STP() {
	// TODO
}

void CPU::NOP() {
	cycles+=2;
}

void CPU::ASL() {
	if(instruction == 0x0A) {
		setC(A & (1<<7));
		setZ(A << 1);
		setN(A << 1);
		A <<= 1;
		cycles += 2;
		return;
	}
	uint8_t arg = fetch();
	uint8_t val = 0;
	switch(instruction) {
		case 0x06: {
			val = read(arg);
			write(arg, val);
			cycles += 5;
			break;
		}
		case 0x0E: {
			uint16_t adr = fetch();
			adr <<= 8;
			adr |= arg;
			val = read(adr);
			write(adr, val<<1);
			cycles += 6;
			break;
		}
	}
	setC(val & (1<<7));
	setZ(val << 1);
	setN(val << 1);
}

void CPU::SLO() {
	// TODO
}

void CPU::PHP() {
	uint8_t prev = P.B;
	P.B = 1;
	push(P);
	P.B = prev;
	cycles += 3;
}

void CPU::LDY() {
	uint8_t arg = fetch();
	uint8_t val = 0;
	switch(instruction) {
		case 0xA0: {
			val = arg;
			cycles += 2;
			break;
		}
	}
	Y = val;
	setZ(Y);
	setN(Y);
}


void CPU::LDA() {
	uint8_t arg = fetch();
	uint8_t val = 0;
	switch(instruction) {
		case 0xA1: {
			val = read(read((arg+X) % 256) + (uint16_t)(read((arg+X+1) % 256)) * 256);
			cycles += 6;
			break;
		}
	}
	A = val;
	setZ(A);
	setN(A);
}


void CPU::LDX() {
	uint8_t arg = fetch();
	uint8_t val = 0;
	switch(instruction) {
		case 0xA2: {
			val = arg;
			cycles += 2;
			break;
		}
	}
	X = val;
	setZ(X);
	setN(X);
}

void CPU::LAX() {
	// TODO
}


void CPU::execute() {
	switch(instruction) {
		case 0x00: BRK(); break;
		case 0x01: ORA(); break;
		case 0x02: STP(); break;
		case 0x03: SLO(); break;
		case 0x04: NOP(); break;
		case 0x05: ORA(); break;
		case 0x06: ASL(); break;
		case 0x07: SLO(); break;
		case 0x08: PHP(); break;
		case 0x09: ORA(); break;
		case 0x0A: ASL(); break;
		case 0x0B: ANC(); break;
		case 0x0C: NOP(); break;
		case 0x0D: ORA(); break;
		case 0x0E: ASL(); break;
		case 0x0F: SLO(); break;
		// case 0xA0: LDY(); break;
		// case 0xA1: LDA(); break;
		// case 0xA2: LDX(); break;
		// case 0xA3: LAX(); break;
	}
}
