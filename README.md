# nvstorage

Minimal C library for storing inventory-style items (`location`, `quantity`, `name`) as compact binary records in a flat file

---
## File format

Each record is written back-to-back with no padding:

|   Field    |      Size       |            Notes             |
|:----------:|:---------------:|:-----------------------------:|
|  location  |     2 bytes     |  `uint16_t`, packed row/col   |
|  quantity  |     2 bytes     |          `uint16_t`           |
|  name_len  |     1 byte      |    length of name in bytes    |
|    name    |`name_len` bytes |  not NUL-terminated on disk   |

---
See `examples.c` for a full runnable walkthrough of every function.
