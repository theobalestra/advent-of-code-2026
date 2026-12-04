#include "string-builder.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct StringBuilder {
	char* data;
	size_t len;
	size_t cap;
};

StringBuilder* init_sb(size_t initial_cap) {
	StringBuilder* sb = malloc(sizeof(StringBuilder));

	sb->data = malloc(sizeof(char) * initial_cap);
	sb->len	 = 0;
	sb->cap	 = initial_cap;

	return sb;
}

bool ensure_capacity(StringBuilder* sb, size_t len) {
	size_t required_len = sb->len + len;

	if (required_len < sb->cap) {
		return true;
	}

	size_t new_cap = sb->len * 2;
	if (new_cap < required_len) {
		new_cap = required_len;
	}

	char* new_data = realloc(sb->data, new_cap);
	if (new_data == NULL) {
		return false;
	}

	sb->data = new_data;
	sb->cap	 = new_cap;

	return true;
}

bool append_sb(StringBuilder* sb, const char* str, size_t len) {
	if (!ensure_capacity(sb, len)) {
		return false;
	}

	memcpy(sb->data + sb->len, str, len);
	sb->len += len;

	return true;
}

bool finish_sb(StringBuilder* sb) { return append_sb(sb, "\0", 1); }

bool appendf_sb(StringBuilder* sb, const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	int needed = vsnprintf(NULL, 0, fmt, args);
	va_end(args);

	if (needed < 0 || !ensure_capacity(sb, (size_t)needed)) {
		return false;
	}

	va_start(args, fmt);
	vsnprintf(sb->data + sb->len, (size_t)needed + 1, fmt, args);
	va_end(args);

	sb->len += (size_t)needed;
	return true;
}

char* read_sb(StringBuilder* sb) { return sb->data; }
size_t length_sb(StringBuilder* sb) { return sb->len; };

void destroy_sb(StringBuilder* sb) {
	free(sb->data);
	free(sb);
}
