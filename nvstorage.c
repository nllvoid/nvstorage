#include <stdio.h>
#include <string.h>
#include "nvstorage.h"

#define ROW_BITS 10
#define COLUMN_BITS (16 - ROW_BITS)

#define MAX_ROW ((1 << ROW_BITS) - 1)
#define MAX_COLUMN ((1 << COLUMN_BITS) - 1)

uint16_t encode_location(uint16_t row, uint16_t column) {
    if (row > MAX_ROW) {
        perror("Wrong ROW size!");
        return 22;
    }
    if (column > MAX_COLUMN) {
        perror("Wrong COLUMN size!");
        return 22;
    }
    return (row << COLUMN_BITS) | (column & MAX_COLUMN);
}

void decode_location(uint16_t location, uint16_t *row, uint16_t *column) {
    *row = location >> COLUMN_BITS;
    *column = location & MAX_COLUMN;
}

int write_item(const struct Item *item, const char *filename) {
    FILE *fptr = fopen(filename, "ab");
    if (!fptr) return -1;

    const uint8_t name_len = (uint8_t) strlen(item->name);

    fwrite(&item->location, sizeof(item->location), 1, fptr);
    fwrite(&item->quantity, sizeof(item->quantity), 1, fptr);
    fwrite(&name_len, sizeof(name_len), 1, fptr);
    fwrite(item->name, 1, name_len, fptr);

    fclose(fptr);
    return 0;
}

int load_items(const char *filename, struct Item **out_items) {
    FILE *fptr = fopen(filename, "rb");
    if (!fptr) return -1;

    struct Item *items = NULL;
    int count = 0;

    struct Item item;
    uint8_t name_len;

    while (fread(&item.location, sizeof(item.location), 1, fptr) == 1) {
        if (fread(&item.quantity, sizeof(item.quantity), 1, fptr) != 1) break;
        if (fread(&name_len, sizeof(name_len), 1, fptr) != 1) break;

        item.name = malloc(name_len + 1);
        if (!item.name) break;
        if (fread(item.name, 1, name_len, fptr) != name_len) {
            free(item.name);
            break;
        }
        item.name[name_len] = '\0';

        struct Item *tmp = realloc(items, (count + 1) * sizeof(struct Item));
        if (!tmp) {
            free(item.name);
            break;
        }
        items = tmp;
        items[count++] = item;
    }

    fclose(fptr);
    *out_items = items;
    return count;
}

int find_by_name(const struct Item *items, const int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) return i;
    }
    return -1;
}

void free_items(struct Item *items, const int count) {
    for (int i = 0; i < count; i++) free(items[i].name);
    free(items);
}

int delete_item(const char *filename, const char *name) {
    struct Item *items;
    int count = load_items(filename, &items);
    if (count < 0) return -1;

    int idx = find_by_name(items, count, name);
    if (idx < 0) {
        free_items(items, count);
        return 0;
    }

    free(items[idx].name);
    for (int i = idx; i < count - 1; i++) {
        items[i] = items[i + 1];
    }
    count--;

    FILE *fptr = fopen(filename, "wb");
    if (!fptr) {
        free_items(items, count);
        return -1;
    }

    for (int i = 0; i < count; i++) {
        uint8_t name_len = (uint8_t) strlen(items[i].name);
        fwrite(&items[i].location, sizeof(items[i].location), 1, fptr);
        fwrite(&items[i].quantity, sizeof(items[i].quantity), 1, fptr);
        fwrite(&name_len, sizeof(name_len), 1, fptr);
        fwrite(items[i].name, 1, name_len, fptr);
    }
    fclose(fptr);

    free_items(items, count);
    return 1;
}

int update_quantity(const char *filename, const char *name, const uint16_t new_quantity) {
    struct Item *items;
    int count = load_items(filename, &items);
    if (count < 0) return -1;

    int idx = find_by_name(items, count, name);
    if (idx < 0) {
        free_items(items, count);
        return 0;
    }

    items[idx].quantity = new_quantity;

    FILE *fptr = fopen(filename, "wb");
    if (!fptr) {
        free_items(items, count);
        return -1;
    }

    for (int i = 0; i < count; i++) {
        uint8_t name_len = (uint8_t) strlen(items[i].name);
        fwrite(&items[i].location, sizeof(items[i].location), 1, fptr);
        fwrite(&items[i].quantity, sizeof(items[i].quantity), 1, fptr);
        fwrite(&name_len, sizeof(name_len), 1, fptr);
        fwrite(items[i].name, 1, name_len, fptr);
    }
    fclose(fptr);

    free_items(items, count);
    return 1;
}
