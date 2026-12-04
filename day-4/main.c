#include "utils/file-reader.h"
#include "utils/string-builder.h"
#include <string.h>

#define FILE_NAME "./day-4/input.txt"

int process_pattern(char* buffer, int len) {
	char pattern[len];

	for (int i = 1; i <= len; i++) {
		memcpy(pattern, buffer, i);

		bool handled = true;
		for (int j = 0; j < len; j++) {
			if (buffer[j] == '?') continue;
			if (buffer[j] == pattern[j % i] || pattern[j % i] == '?') {
				pattern[j % i] = buffer[j];
				continue;
			}

			handled = false;
			break;
		}

		if (handled) return i;
	}

	return len;
}

int main(int argc, char const* argv[]) {
	FileReader fr;
	init_file_reader(&fr, FILE_NAME);

	StringBuilder* sb = init_sb(4096);
	char n;
	int len = 0;

	int total_instructions = 0;
	while ((n = read_next(&fr)) != '\0') {
		if (n == '\n') {
			total_instructions += process_pattern(read_sb(sb) + (length_sb(sb) - len), len);
			len					= 0;
			continue;
		}

		len++;
		append_sb(sb, &n, 1);
	}

	if (len > 0) {
		total_instructions += process_pattern(read_sb(sb) + length_sb(sb) - len, len);
	}

	printf("Total number of instructions: %d\n", total_instructions);

	printf("Single pass instructions: %d\n", process_pattern(read_sb(sb), length_sb(sb)));

	destroy_file_reader(&fr);
	return 0;
}
