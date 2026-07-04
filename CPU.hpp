#ifndef CPU_HPP
#define CPU_HPP

#include <stdint.h>

class Bus {
	public:
		virtual uint8_t read(uint16_t address) = 0;
		virtual void write(uint16_t adress, uint8_t val) = 0;

}; // a byte adressable 16 bit address bus

typedef struct {
	uint8_t C: 1;
	uint8_t Z: 1;
	uint8_t I: 1;
	uint8_t D: 1;
	uint8_t B: 1;
	uint8_t U: 1;
	uint8_t V: 1;
	uint8_t N: 1;
};

class CPU {
	public:
		Cpu(Bus &b) : bus(b);
	private:
		Bus &bus;
		uint8_t A;
		uint8_t X;
		uint8_t Y;
		uint16_t PC;
		uint8_t S;
		struct {
			uint8_t C: 1;
			uint8_t Z: 1;
			uint8_t I: 1;
			uint8_t D: 1;
			uint8_t B: 1;
			uint8_t U: 1;
			uint8_t V: 1;
			uint8_t N: 1;
		} P;
		uint8_t instruction;
		void execute();
		void fetch();
		void BRK(), ORA(), STP(), SLO(), NOP(), ASL();
		uint8_t read(uint16_t address);
		void write(uint16_t address, uint8_t val);
		uint64_t cycles = 0;
		void setN(uint8_t val), setZ(uint8_t val);
};

#endif
