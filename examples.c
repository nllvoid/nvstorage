//
// Created by yevhenii on 17.07.2026.
//
#include <stdint.h>
#include <stdio.h>
#include "nvstorage.h"

#define FILENAME "/tmp/items_example.bin"

static void print_all_items(const char *filename) {
    struct Item *items;
    int count = load_items(filename, &items);

    if (count < 0) {
        printf("  (failed to load file)\n");
        return;
    }

    printf("  %d item(s):\n", count);
    for (int i = 0; i < count; i++) {
        uint16_t row, col;
        decode_location(items[i].location, &row, &col);
        printf("    [%d] row=%u col=%u qty=%u name=%s\n",
               i, row, col, items[i].quantity, items[i].name);
    }

    free_items(items, count);
}

int main(void) {
    remove(FILENAME);

    printf("Example 1: encode/decode location\n");
    uint16_t loc = encode_location(10, 190);
    uint16_t row, col;
    decode_location(loc, &row, &col);
    printf("  encoded location = %u\n", loc);
    printf("  decoded row=%u col=%u\n\n", row, col);

    printf("Example 2: write_item (append 3 items)\n");
    struct Item a = { encode_location(1, 5),  50, "Arduino Nano" };
    struct Item b = { encode_location(2, 12), 10, "ESP32" };
    struct Item c = { encode_location(3, 8),  99, "Resistor 10k" };

    write_item(&a, FILENAME);
    write_item(&b, FILENAME);
    write_item(&c, FILENAME);
    print_all_items(FILENAME);
    printf("\n");

    printf("Example 3: load_items\n");
    struct Item *items;
    int count = load_items(FILENAME, &items);
    printf("  loaded %d items into memory\n\n", count);

    printf("Example 4: find_by_name\n");
    int idx = find_by_name(items, count, "ESP32");
    if (idx >= 0) {
        printf("  found 'ESP32' at index %d (quantity=%u)\n", idx, items[idx].quantity);
    } else {
        printf("  'ESP32' not found\n");
    }

    idx = find_by_name(items, count, "Nonexistent");
    printf("  search for 'Nonexistent' returned index %d\n\n", idx);

    free_items(items, count);

    printf("Example 5: update_quantity\n");
    int result = update_quantity(FILENAME, "ESP32", 500);
    printf("  update_quantity('ESP32', 500) returned %d\n", result);
    print_all_items(FILENAME);
    printf("\n");

    printf("Example 6: delete_item\n");
    result = delete_item(FILENAME, "Arduino Nano");
    printf("  delete_item('Arduino Nano') returned %d\n", result);
    print_all_items(FILENAME);
    printf("\n");

    printf("Example 7: delete_item (name not found)\n");
    result = delete_item(FILENAME, "Nonexistent");
    printf("  delete_item('Nonexistent') returned %d (expected 0)\n\n", result);

    return 0;
}