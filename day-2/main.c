#include "../utils/file-reader.h"
#include <stdint.h>

#define FILE_NAME "./day-2/input.txt"

const char pattern[6] = "roygbv";

void total_distance_traveled(FileReader* fr) {
	size_t full_counter = 0, current_counter = 0;
	uint8_t pos = 0;

	char n;
	while ((n = read_next(fr)) != '\0') {
		while (pattern[pos] != n || current_counter == 0) {
			current_counter++;
			pos = (pos + 1) % 6;
		}

		full_counter	+= current_counter;
		current_counter	 = 0;
	}

	printf("Total traveled: %zu\n", full_counter);
}

void maximize_travel_distance(FileReader* fr) {
	uint16_t counters[122] = {0};

	char n;
	while ((n = read_next(fr)) != '\0') {
		counters[n]++;
	}

	// Optimized
	size_t traveled = counters['r'] * 6;
	uint8_t cur		= 0;

	counters['r'] = 0;

	for (int s = 0; s < 5; s++) {
		for (int dist = 5; dist > 0; dist--) {
			uint8_t next_idx = (cur + dist) % 6;
			char next		 = pattern[next_idx];

			if (counters[next] == 0) continue;

			traveled	   += dist + (counters[next] - 1) * 6;
			counters[next]	= 0;
			cur				= next_idx;
			break;
		}
	}

	// Brute force

	// char distances[122][6] = {
	// 	['r'] = {'o', 'y', 'g', 'b', 'v', 'r'}, ['o'] = {'y', 'g', 'b', 'v', 'r', 'o'},
	// 	['y'] = {'g', 'b', 'v', 'r', 'o', 'y'}, ['g'] = {'b', 'v', 'r', 'o', 'y', 'g'},
	// 	['b'] = {'v', 'r', 'o', 'y', 'g', 'b'}, ['v'] = {'r', 'o', 'y', 'g', 'b', 'v'},
	// };

	// size_t traveled = 0;
	// char cur		= 'r';
	// while (cur != '\0') {
	// 	bool handled = false;

	// 	for (int i = 5; i >= 0; i--) {
	// 		char inspect_char = distances[cur - 'a'][i];

	// 		if (counters[inspect_char - 'a'] == 0) continue;

	// 		traveled += i + 1;
	// 		counters[inspect_char - 'a']--;
	// 		cur		= inspect_char;
	// 		handled = true;
	// 		break;
	// 	}

	// 	if (!handled) break;
	// }

	printf("Maximized travel distance: %zu\n", traveled);
}

int main(int argc, char const* argv[]) {
	FileReader fr;
	init_file_reader(&fr, FILE_NAME);

	total_distance_traveled(&fr);

	reset_file_reader(&fr);

	maximize_travel_distance(&fr);

	destroy_file_reader(&fr);
}
