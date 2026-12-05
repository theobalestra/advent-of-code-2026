#include <stdint.h>
#include <stdio.h>

#define NUM_INSTRUCTIONS 9
// #define NUM_INSTRUCTIONS 6

typedef enum {
	IT_PUSH,
	IT_MULTIPLY,
	IT_DIVIDE,
	IT_SWAP,
	IT_OCT,
	IT_POP,
} InstructionType;

typedef struct {
	int a;
	int b;
} SwapInstruction;

typedef struct {
	InstructionType type;
	union {
		int push;
		int multiply;
		int divide;
		SwapInstruction swap;
	};
} Instruction;

Instruction create_push_instruction(int p) {
	Instruction ins = {.type = IT_PUSH, .push = p};
	return ins;
}

Instruction create_multiply_instruction(int m) {
	Instruction ins = {.type = IT_MULTIPLY, .multiply = m};
	return ins;
}

Instruction create_divide_instruction(int d) {
	Instruction ins = {.type = IT_DIVIDE, .divide = d};
	return ins;
}

Instruction create_swap_instruction(int a, int b) {
	SwapInstruction si = {.a = a, .b = b};

	Instruction ins = {.type = IT_SWAP, .swap = si};
	return ins;
}

Instruction create_oct_instruction() {
	Instruction ins = {.type = IT_OCT};
	return ins;
}

Instruction create_pop_instruction() {
	Instruction ins = {.type = IT_POP};
	return ins;
}

int process_instruction(int inp, Instruction instruction) {
	switch (instruction.type) {
	case IT_PUSH:
		if (inp == 444444444) {
			printf("Test");
		}
		return inp == 0 ? instruction.push : inp * 10 + instruction.push;
	case IT_MULTIPLY:
		return inp * instruction.multiply;
	case IT_DIVIDE:
		return inp / instruction.divide;
	case IT_SWAP: {
		int n = 0;
		if (inp == 0) {
			if (inp == instruction.swap.a) return instruction.swap.b;
			return 0;
		}

		for (int s = 1; s <= inp; s *= 10) {
			int num	 = (inp / s) % 10;
			n		+= (num == instruction.swap.a ? instruction.swap.b : num) * s;
		}

		return n;
	}
	case IT_OCT:
		int rem		  = inp;
		int pow_coeff = 1;
		while (pow_coeff <= rem)
			pow_coeff *= 8;
		pow_coeff /= 8;

		int n = 0;
		while (pow_coeff > 0) {
			int offset	= rem / pow_coeff;
			rem		   %= pow_coeff;
			n			= n * 10 + offset;
			pow_coeff  /= 8;
		}

		return n;
	case IT_POP:
		return inp / 10;
	}
}

typedef struct {
	int len;
	int data[300];
} Set;

void init_set(Set* set) { set->len = 0; }

bool push_set(Set* set, int val) {
	for (int i = 0; i < set->len; i++) {
		if (set->data[i] == val) return false;
	}

	set->data[set->len++] = val;

	return true;
}

void recurse_depth(Instruction ins[NUM_INSTRUCTIONS], Set* set, uint16_t* total, int num, int max_depth, int depth) {
	for (int i = 0; i < NUM_INSTRUCTIONS; i++) {
		int val = process_instruction(num, ins[i]);
		if (push_set(set, val)) {
			(*total) += val;
		}

		if (depth < max_depth) recurse_depth(ins, set, total, val, max_depth, depth + 1);
	}
}

void recurse_max_val(Instruction ins[NUM_INSTRUCTIONS], bool seen[10000], uint64_t* total, int num, int max_val) {
	for (int i = 0; i < NUM_INSTRUCTIONS; i++) {
		int val = process_instruction(num, ins[i]);
		if (val > max_val || seen[val]) continue;

		(*total) += val;

		seen[val] = true;
		recurse_max_val(ins, seen, total, val, max_val);
	}
}

int main(int argc, char const* argv[]) {
	// [oct] [*7] [4] [0->3] [9] [*6] [1->9] [/3] [bksp]
	Instruction ins[NUM_INSTRUCTIONS] = {
		create_oct_instruction(),	   create_multiply_instruction(7), create_push_instruction(4),
		create_swap_instruction(0, 3), create_push_instruction(9),	   create_multiply_instruction(6),
		create_swap_instruction(1, 9), create_divide_instruction(3),   create_pop_instruction()};

	// [9] [*9] [/2] [1->9] [oct] [bksp]
	// Instruction ins[NUM_INSTRUCTIONS] = {create_push_instruction(9),   create_multiply_instruction(9),
	// 									 create_divide_instruction(2), create_swap_instruction(1, 9),
	// 									 create_oct_instruction(),	   create_pop_instruction()};

	Set recurse_set;
	init_set(&recurse_set);

	uint16_t total_max_depth = 0;
	recurse_depth(ins, &recurse_set, &total_max_depth, 0, 3, 1);

	printf("Max depth total: %d\n", total_max_depth);

	bool seen[10000] = {false};

	uint64_t total_max_value = 0;
	recurse_max_val(ins, seen, &total_max_value, 0, 9999);

	printf("Max value total: %llu\n", total_max_value);

	return 0;
}
