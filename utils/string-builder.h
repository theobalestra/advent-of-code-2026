#ifndef STRING_BUILDER_H
#define STRING_BUILDER_H

#include <stdlib.h>

typedef struct StringBuilder StringBuilder;

StringBuilder* init_sb(size_t initial_cap);
void destroy_sb(StringBuilder* sb);

bool append_sb(StringBuilder* sb, const char* str, size_t len);
bool appendf_sb(StringBuilder* sb, const char* fmt, ...);
bool finish_sb(StringBuilder* sb);

char* read_sb(StringBuilder* sb);
size_t length_sb(StringBuilder* sb);

#endif
