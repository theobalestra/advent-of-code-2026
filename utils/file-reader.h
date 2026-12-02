
#include <stddef.h>
#include <stdio.h>

typedef struct {
	char buffer[1024];
	size_t buf_size;
	size_t pos;
	FILE* fd;
} FileReader;

bool init_file_reader(FileReader* fr, const char* file_path);
void destroy_file_reader(FileReader* fr);

void reset_file_reader(FileReader* fr);
char read_next(FileReader* fr);
