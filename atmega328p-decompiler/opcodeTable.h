#pragma once

typedef struct Opcode_t
{
	const char* syntax;
	const char* operands;
	const char* opcode;
}Opcode_t;

//operand to key func

Opcode_t opcodeTable[] = {
	{ "ADC Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0001 11rd dddd rrrr" },
	{ "ADD Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0000 11rd dddd rrrr" },
	{ "ADIW Rd+1:Rd,K", "d ∈ {24,26,28,30}, 0 ≤ K ≤ 63", "1001 0110 KKdd KKKK" },
	{ "AND Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0010 00rd dddd rrrr" },
	{ "ANDI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0111 KKKK dddd KKKK" },
	{ "ASR Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0101" },
	{ "BCLR s", "0 ≤ s ≤ 7", "1001 0100 1sss 1000" },
	{ "BLD Rd,b", "0 ≤ d ≤ 31, 0 ≤ b ≤ 7", "1111 100d dddd 0bbb" },
	{ "BRBC s,k", "0 ≤ s ≤ 7, -64 ≤ k ≤ +63", "1111 01kk kkkk ksss" },
	{ "BRBS s,k", "0 ≤ s ≤ 7, -64 ≤ k ≤ +63", "1111 00kk kkkk ksss" },
	{ "BRCC k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k000" },
	{ "BRCS k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k000" },
	{ "BREAK", "None", "1001 0101 1001 1000" },
	{ "BREQ k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k001" },
	{ "BRGE k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k100" },
	{ "BRHC k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k101" },
	{ "BRHS k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k101" },
	{ "BRID k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k111" },
	{ "BRIE k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k111" },
	{ "BRLO k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k000" },
	{ "BRLT k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k100" },
	{ "BRMI k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k010" },
	{ "BRNE k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k001" },
	{ "BRPL k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k010" },
	{ "BRSH k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k000" },
	{ "BRTC k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k110" },
	{ "BRTS k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k110" },
	{ "BRVC k", "-64 ≤ k ≤ +63", "1111 01kk kkkk k011" },
	{ "BRVS k", "-64 ≤ k ≤ +63", "1111 00kk kkkk k011" },
	{ "BSET s", "0 ≤ s ≤ 7", "1001 0100 0sss 1000" },
	{ "BST Rd,b", "0 ≤ d ≤ 31, 0 ≤ b ≤ 7", "1111 101d dddd 0bbb" },
	//{ "CALL k", "0 ≤ k < 64K", "1001 010k kkkk 111k kkkk kkkk kkkk kkkk" }, fix 32bit also 2 varients figure it out
	{ "CBI A,b", "0 ≤ A ≤ 31, 0 ≤ b ≤ 7", "1001 1000 AAAA Abbb" },
	{ "CBR Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0111 KKKK dddd KKKK" },//TODO CHECK THE K COMPLEMENTED (FLIPED BITS ?)
	{ "CLC", "None", "1001 0100 1000 1000" },
	{ "CLH", "None", "1001 0100 1101 1000" },
	{ "CLI", "None", "1001 0100 1111 1000" },
	{ "CLN", "None", "1001 0100 1010 1000" },
	{ "CLR Rd", "0 ≤ d ≤ 31", "0010 01dd dddd dddd" },
	{ "CLS", "None", "1001 0100 1100 1000" },
	{ "CLT", "None", "1001 0100 1110 1000" },
	{ "CLV", "None", "1001 0100 1011 1000" },
	{ "CLZ", "None", "1001 0100 1001 1000" },
	{ "COM Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0000" },
	{ "CP Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0001 01rd dddd rrrr" },
	{ "CPC Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0000 01rd dddd rrrr" },
	{ "CPI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0011 KKKK dddd KKKK" },
	{ "CPSE Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0001 00rd dddd rrrr" },
	{ "DEC Rd", "0 ≤ d ≤ 31", "1001 010d dddd 1010" },
	{ "DES K", "0x00≤K≤0x0F", "1001 0100 KKKK 1011" }, //not used on atmega328p
	{ "EOR Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0010 01rd dddd rrrr" },
	{ "FMUL Rd,Rr", "16 ≤ d ≤ 23, 16 ≤ r ≤ 23", "0000 0011 0ddd 1rrr" },
	{ "FMULS Rd,Rr", "16 ≤ d ≤ 23, 16 ≤ r ≤ 23", "0000 0011 1ddd 0rrr"},
	{ "FMULSU Rd,Rr", "16 ≤ d ≤ 23, 16 ≤ r ≤ 23", "0000 0011 1ddd 1rrr" },
	{ "ICALL", "None", "1001 0101 0000 1001" },
	{ "IJMP", "None", "1001 0100 0000 1001" },
	{ "IN Rd,A", "0 ≤ d ≤ 31, 0 ≤ A ≤ 63", "1011 0AAd dddd AAAA" },
	{ "INC Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0011" },
	//{ "JMP k", "0 ≤ k < 4M", "1001 010k kkkk 110k kkkk kkkk kkkk kkkk" }, fix 32bit varients figure it out
	{ "LAC Z,Rd", "0 ≤ d ≤ 31", "1001 001r rrrr 0110" },
	{ "LAS Z,Rd", "0 ≤ d ≤ 31", "1001 001r rrrr 0101" },
	{ "LAT Z,Rd", "0 ≤ d ≤ 31", "1001 001r rrrr 0111" },
	{ "LD Rd, X", "0 ≤ d ≤ 31", "1001 000d dddd 1100" },
	{ "LD Rd, X+", "0 ≤ d ≤ 31", "1001 000d dddd 1101" },//varients
	{ "LD Rd, -X", "0 ≤ d ≤ 31", "1001 000d dddd 1110" },//varients
	{ "LD Rd, Y", "0 ≤ d ≤ 31", "1000 000d dddd 1000" },
	{ "LD Rd, Y+", "0 ≤ d ≤ 31", "1001 000d dddd 1001" },//varients
	{ "LD Rd, -Y", "0 ≤ d ≤ 31", "1001 000d dddd 1010" },//varients
	{ "LDD Rd, Y+q", "0 ≤ d ≤ 31, 0 ≤ q ≤ 63", "10q0 qq0d dddd 1qqq"},//varients
	{ "LD Rd, Z", "0 ≤ d ≤ 31", "1000 000d dddd 0000" },
	{ "LD Rd, Z+", "0 ≤ d ≤ 31", "1001 000d dddd 0001" },//varients
	{ "LD Rd, -Z", "0 ≤ d ≤ 31", "1001 000d dddd 0010" },//varients
	{ "LDD Rd, Z+q", "0 ≤ d ≤ 31, 0 ≤ q ≤ 63", "10q0 qq0d dddd 0qqq" },//varients
	{ "LDI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "1110 KKKK dddd KKKK" },
	//{ "LDS Rd,k", "0 ≤ d ≤ 31, 0 ≤ k ≤ 65535", "1001 000d dddd 0000 kkkk kkkk kkkk kkkk" }, fix 32bit varients figure it out
	{ "LPM", "None", "1001 0101 1100 1000" },// R0 implied
	{ "LPM Rd, Z", "0 ≤ d ≤ 31", "1001 000d dddd 0100" }, //varients
	{ "LPM Rd, Z+", "0 ≤ d ≤ 31", "1001 000d dddd 0101" },//varients
	{ "LSL Rd", "0 ≤ d ≤ 31", "0000 11dd dddd dddd" },
	{ "LSR Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0110" },
	{ "MOV Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0010 11rd dddd rrrr" },
	{ "MOVW Rd+1:Rd,Rr+1:Rr", "d ∈ {0,2,...,30}, r ∈ {0,2,...,30}", "0000 0001 dddd rrrr" },
	{ "MUL Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "1001 11rd dddd rrrr" },
	{ "MULS Rd,Rr", "16 ≤ d ≤ 31, 16 ≤ r ≤ 31", "0000 0010 dddd rrrr" },
	{ "MULSU Rd,Rr", "16 ≤ d ≤ 23, 16 ≤ r ≤ 23", "0000 0011 0ddd 0rrr" },
	{ "NEG Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0001" },
	{ "NOP", "None", "0000 0000 0000 0000" },
	{ "OR Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0010 10rd dddd rrrr" },
	{ "ORI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0110 KKKK dddd KKKK" },
	{ "OUT A,Rr", "0 ≤ r ≤ 31, 0 ≤ A ≤ 63", "1011 1AAr rrrr AAAA" },
	{ "POP Rd", "0 ≤ d ≤ 31", "1001 000d dddd 1111" },
	{ "PUSH Rr", "0 ≤ r ≤ 31", "1001 001d dddd 1111" },
	{ "RCALL k", "-2K ≤ k < 2K", "1101 kkkk kkkk kkkk" },
	{ "RET", "None", "1001 0101 0000 1000" },
	{ "RETI", "None", "1001 0101 0001 1000" },
	{ "RJMP", "k -2K ≤ k < 2K", "1100 kkkk kkkk kkkk" },
	{ "ROL Rd", "0 ≤ d ≤ 31", "0001 11dd dddd dddd" },
	{ "ROR Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0111" },
	{ "SBC Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31", "0000 10rd dddd rrrr" },
	{ "SBCI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0100 KKKK dddd KKKK" },
	{ "SBI A,b", "0 ≤ A ≤ 31, 0 ≤ b ≤ 7", "1001 1010 AAAA Abbb" },
	{ "SBIC A,b", "0 ≤ A ≤ 31, 0 ≤ b ≤ 7", "1001 1001 AAAA Abbb" },
	{ "SBIS A,b", "0 ≤ A ≤ 31, 0 ≤ b ≤ 7", "1001 1011 AAAA Abbb" },
	{ "SBIW Rd+1:Rd,K", "d ∈ {24,26,28,30}, 0 ≤ K ≤ 63", "1001 0111 KKdd KKKK" },
	{ "SBR Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0110 KKKK dddd KKKK" },
	{ "SBRC Rr,b", "0 ≤ r ≤ 31, 0 ≤ b ≤ 7", "1111 110r rrrr 0bbb" },
	{ "SBRS Rr,b", "0 ≤ r ≤ 31, 0 ≤ b ≤ 7", "1111 111r rrrr 0bbb" },
	{ "SEC", "None", "1001 0100 0000 1000" },
	{ "SEH", "None", "1001 0100 0101 1000" },
	{ "SEI", "None", "1001 0100 0111 1000" },
	{ "SEN", "None", "1001 0100 0010 1000" },
	{ "SER Rd", "16 ≤ d ≤ 31", "1110 1111 dddd 1111" },
	{ "SES", "None", "1001 0100 0100 1000" },
	{ "SET", "None", "1001 0100 0110 1000" },
	{ "SEV", "None", "1001 0100 0011 1000" },
	{ "SEZ", "None", "1001 0100 0001 1000" },
	{ "SLEEP", "None", "1001 0101 1000 1000" },
	{ "SPM", "None", "1001 0101 1110 1000" },
	{ "ST X, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 1100" },
	{ "ST X+, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 1101" },//varients
	{ "ST -X, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 1110" },//varients
	{ "ST Y, Rr", "0 ≤ r ≤ 31", "1000 001r rrrr 1000" },
	{ "ST Y+, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 1001" },//varients
	{ "ST -Y, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 1010" },//varients
	{ "STD Y+q, Rr", "0 ≤ r ≤ 31, 0 ≤ q ≤ 63", "10q0 qq1r rrrr 1qqq" },//varients
	{ "ST Z, Rr", "0 ≤ r ≤ 31", "1000 001r rrrr 0000" },
	{ "ST Z+, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 0001" },//varients
	{ "ST -Z, Rr", "0 ≤ r ≤ 31", "1001 001r rrrr 0010" },//varients
	{ "STD Z+q, Rr", "0 ≤ r ≤ 31, 0 ≤ q ≤ 63", "10q0 qq1r rrrr 0qqq" },//varients
	//{ "STS k,Rr", "0 ≤ r ≤ 31, 0 ≤ k ≤ 65535", "1001 001d dddd 0000 kkkk kkkk kkkk kkkk"}, fix 32bits
	{ "SUB Rd,Rr", "0 ≤ d ≤ 31, 0 ≤ r ≤ 31 ", "0001 10rd dddd rrrr" },
	{ "SUBI Rd,K", "16 ≤ d ≤ 31, 0 ≤ K ≤ 255", "0101 KKKK dddd KKKK" },
	{ "SWAP Rd", "0 ≤ d ≤ 31", "1001 010d dddd 0010" },
	{ "TST Rd", "0 ≤ d ≤ 31", "0010 00dd dddd dddd" },
	{ "WDR", "None", "1001 0101 1010 1000" },
	{ "XCH Z,Rd", "0 ≤ d ≤ 31", "1001 001r rrrr 0100" },
};