//
// Created by yevhenii on 17.07.2026.
//

#ifndef NVSTORAGE_H
#define NVSTORAGE_H
#include <stdlib.h>

struct Item {
    uint16_t location;
    uint16_t quantity;
    char *name;
};

uint16_t encode_location(uint16_t row, uint16_t column);
void decode_location(uint16_t location, uint16_t *row, uint16_t *column);
int write_item(const struct Item *item, const char *filename);
int load_items(const char *filename, struct Item **out_items);
int find_by_name(const struct Item *items, int count, const char *name);
void free_items(struct Item *items, int count);
int delete_item(const char *filename, const char *name);
int update_quantity(const char *filename, const char *name, uint16_t new_quantity);

#endif //NVSTORAGE_H