#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define FILE_NAME "./day-1/input.txt"

typedef struct {
	char buffer[1024];
	size_t buf_size;
	size_t pos;
	FILE* fd;
} FileReader;

bool init_file_reader(FileReader* fr, const char* file_path) {
	FILE* fd = fopen(file_path, "r");

	if (fd == NULL) {
		fprintf(stderr, "Failed to open file: %s\n", file_path);
		return false;
	}

	fr->pos = 0;
	fr->fd	= fd;

	fr->buf_size = fread(&fr->buffer, 1, 1024, fd);

	return true;
}

char read_next(FileReader* fr) {
	if (fr->pos == 1024) {
		fr->buf_size = fread(&fr->buffer, 1, 1024, fr->fd);
		fr->pos		 = 0;
	}

	if (fr->pos == fr->buf_size) {
		return '\0';
	}

	size_t old_pos = fr->pos;
	fr->pos++;

	return fr->buffer[old_pos];
}

void destroy_file_reader(FileReader* fr) { fclose(fr->fd); }

int main(int argc, char const* argv[]) {
	FileReader fr;

	if (!init_file_reader(&fr, FILE_NAME)) {
		return 1;
	}

	char n;
	uint16_t cur = 0;

	// the input only has max value of 999
	uint16_t counters[1000] = {0};

	while ((n = read_next(&fr)) != '\0') {
		if (n == '\n') {
			counters[cur] += 1;
			cur			   = 0;
			continue;
		}

		cur *= 10;
		cur += n - '0';
	}

	counters[cur] += 1;

	uint16_t largest[3];
	largest[0] = UINT16_MAX;
	largest[1] = UINT16_MAX;
	largest[2] = UINT16_MAX;

	uint16_t smallest[3];
	smallest[0] = UINT16_MAX;
	smallest[1] = UINT16_MAX;
	smallest[2] = UINT16_MAX;

	for (uint16_t val = 0; val < 1000; val++) {
		if (counters[val] == 0) continue;

		for (uint8_t i = 0; i < 3; i++) {
			if (largest[i] == UINT16_MAX || counters[val] > counters[largest[i]]) {
				for (int j = 2; j > i; j--) {
					largest[j] = largest[j - 1];
				}
				largest[i] = val;
				break;
			}
		}

		for (uint8_t i = 0; i < 3; i++) {
			if (smallest[i] == UINT16_MAX || counters[val] < counters[smallest[i]]) {
				for (int j = 2; j > i; j--) {
					smallest[j] = smallest[j - 1];
				}
				smallest[i] = val;
				break;
			}
		}
	}

	printf("Largest: %llu\n", (uint64_t)largest[0] * largest[1] * largest[2]);
	printf("Smallest: %llu\n", (uint64_t)smallest[0] * smallest[1] * smallest[2]);

	destroy_file_reader(&fr);

	return 0;
}
