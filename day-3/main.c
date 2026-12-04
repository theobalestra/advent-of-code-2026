#include "utils/file-reader.h"

#define FILE_NAME "./day-3/input.txt"
#define SIZE	  141
// #define FILE_NAME "./day-3/scratch.txt"
// #define SIZE	  7

int square_boxes(bool data[SIZE][SIZE]) {
	int box_count = 0;

	for (int y = 0; y < SIZE; y++) {
		for (int x = 0; x < SIZE; x++) {
			if (!data[y][x]) continue;

			for (int off = 1; off < SIZE - y && x + off < SIZE; off++) {
				int x_off = x + off;
				if (!data[y][x_off]) continue;

				if (data[y + off][x] && data[y + off][x_off]) box_count++;
			}
		}
	}

	return box_count;
}

int rotated_boxes(bool data[SIZE][SIZE]) {
	int box_count = 0;

	for (int y = 0; y < SIZE; y++) {
		for (int x = 0; x < SIZE; x++) {
			if (!data[y][x]) continue;

			for (int y_off = 1; y_off < SIZE - y && y_off <= x; y_off++) {
				for (int x_off = 1; x_off < SIZE - x && y + x_off + y_off < SIZE; x_off++) {
					if (!data[y + y_off][x + x_off]) continue;

					if (data[y + x_off][x - y_off] && data[y + x_off + y_off][x - y_off + x_off]) box_count++;
				}
			}
		}
	}

	return box_count;
}

int main(int argc, char const* argv[]) {
	FileReader fr;
	init_file_reader(&fr, FILE_NAME);

	bool data[SIZE][SIZE] = {{false}};

	char n;
	int pos = 0;
	while ((n = read_next(&fr)) != '\0') {
		if (n == '\n') {
			continue;
		}

		data[pos / SIZE][pos % SIZE] = n == '#' ? true : false;
		pos++;
	}

	int square = square_boxes(data);
	printf("Number of square boxes: %d\n", square);

	int rotated = rotated_boxes(data);
	printf("Number of rotated + square boxes: %d\n", square + rotated);

	destroy_file_reader(&fr);
	return 0;
}
