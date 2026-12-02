#include "file-reader.h"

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

void reset_file_reader(FileReader* fr) {
	fr->pos = 0;

	fseek(fr->fd, 0, SEEK_SET);
	fr->buf_size = fread(&fr->buffer, 1, 1024, fr->fd);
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
