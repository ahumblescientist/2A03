#ifndef CPU_HPP
#define CPU_HPP

#include <stdint.h>

class Bus {
	public:
		virtual uint8_t read(uint16_t address) = 0;
		virtual void write(uint16_t adress) = 0;

}; // a byte adressable 16 bit address bus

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
		uint8_t P;
		uint8_t instruction;
		void execute();
		void fetch();
};

#endif
