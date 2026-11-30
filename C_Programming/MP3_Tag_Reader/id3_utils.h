#ifndef ID3_UTILS_H
#define ID3_UTILS_H

typedef struct {
    char *version;
    char *title;
    char *artist;
    char *album;
    char *year;
    char *comment;
    char *genre;
}TagData;

TagData *create_tag_data();

void free_tag_data(TagData *data);

#endif
