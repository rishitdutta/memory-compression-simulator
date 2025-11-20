#ifndef MEMORY_SYSTEM_H
#define MEMORY_SYSTEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// --- Constants ---
#define PAGE_SIZE 4096
#define NUM_VIRTUAL_PAGES 64
#define NUM_PHYSICAL_FRAMES 16

// --- Data Structures ---
typedef struct
{
    int is_valid;          // 1 = In RAM
    int frame_number;      // Physical frame index
    int is_compressed;     // 1 = Compressed in heap
    char *compressed_data; // Pointer to heap memory
    int compressed_size;   // Size in bytes
    int last_access_time;  // For LRU
} PageTableEntry;

typedef struct
{
    int is_occupied;
    int virtual_page_index;
    char data[PAGE_SIZE];
} PhysicalFrame;

typedef struct
{
    PageTableEntry page_table[NUM_VIRTUAL_PAGES];
    PhysicalFrame frames[NUM_PHYSICAL_FRAMES];
    int current_time;
    int hits;
    int faults;
    int compressions;
    int decompressions;
} MemorySystem;

// --- Global Variables (Extern) ---
// Defined in memory_manager.c
extern MemorySystem sys;
// Defined in main.c
extern FILE *log_file;

// --- Function Prototypes ---

// From compression.c
void generate_page_content(char *buffer, int pattern_type);
int compress_page(char *input, char **output_ptr);
void decompress_page(char *input, int input_size, char *output);

// From memory_manager.c
void initialize_system();
void access_page(int page_id, int content_type_if_new);
void print_memory_map();
void print_stats();

#endif