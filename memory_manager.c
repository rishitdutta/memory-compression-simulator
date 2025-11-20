#include "memory_system.h"

MemorySystem sys; // Global Definition

void initialize_system()
{
    memset(&sys, 0, sizeof(MemorySystem));
    for (int i = 0; i < NUM_VIRTUAL_PAGES; i++)
        sys.page_table[i].is_valid = 0;
    for (int i = 0; i < NUM_PHYSICAL_FRAMES; i++)
        sys.frames[i].is_occupied = 0;
}

// Helper: Find LRU Victim
int get_lru_victim()
{
    int victim_frame = -1;
    int min_time = 2147483647;

    for (int i = 0; i < NUM_PHYSICAL_FRAMES; i++)
    {
        int v_page = sys.frames[i].virtual_page_index;
        if (sys.page_table[v_page].last_access_time < min_time)
        {
            min_time = sys.page_table[v_page].last_access_time;
            victim_frame = i;
        }
    }
    return victim_frame;
}

// Evict Page -> Compress -> Store in Heap
void evict_page(int frame_idx)
{
    int v_page_idx = sys.frames[frame_idx].virtual_page_index;
    printf("   [Evicting] Frame %d (Page %d) -> Compressing... ", frame_idx, v_page_idx);

    char *compressed_data;
    int size = compress_page(sys.frames[frame_idx].data, &compressed_data);

    // LOGGING
    if (log_file)
        fprintf(log_file, "%d,Compress,%d,%d\n", sys.current_time, v_page_idx, size);

    sys.page_table[v_page_idx].is_valid = 0;
    sys.page_table[v_page_idx].is_compressed = 1;
    sys.page_table[v_page_idx].compressed_data = compressed_data;
    sys.page_table[v_page_idx].compressed_size = size;

    sys.frames[frame_idx].is_occupied = 0;
    sys.compressions++;

    printf("Saved %d bytes (Size: %d)\n", PAGE_SIZE - size, size);
}

// Main Access Logic
void access_page(int page_id, int content_type_if_new)
{
    sys.current_time++;

    // HIT
    if (sys.page_table[page_id].is_valid)
    {
        sys.hits++;
        sys.page_table[page_id].last_access_time = sys.current_time;
        if (log_file)
            fprintf(log_file, "%d,Hit,%d,0\n", sys.current_time, page_id);
        return;
    }

    // FAULT
    sys.faults++;
    printf(" [Fault] Page %d accessing... ", page_id);

    int frame_idx = -1;
    for (int i = 0; i < NUM_PHYSICAL_FRAMES; i++)
    {
        if (!sys.frames[i].is_occupied)
        {
            frame_idx = i;
            break;
        }
    }

    if (frame_idx == -1)
    {
        frame_idx = get_lru_victim();
        evict_page(frame_idx);
    }

    if (sys.page_table[page_id].is_compressed)
    {
        printf("   [Restore] Decompressing Page %d... ", page_id);
        decompress_page(sys.page_table[page_id].compressed_data,
                        sys.page_table[page_id].compressed_size,
                        sys.frames[frame_idx].data);
        free(sys.page_table[page_id].compressed_data);
        sys.page_table[page_id].is_compressed = 0;
        sys.decompressions++;
    }
    else
    {
        printf("   [New] Generating fresh content... ");
        generate_page_content(sys.frames[frame_idx].data, content_type_if_new);
    }

    sys.frames[frame_idx].is_occupied = 1;
    sys.frames[frame_idx].virtual_page_index = page_id;
    sys.page_table[page_id].is_valid = 1;
    sys.page_table[page_id].frame_number = frame_idx;
    sys.page_table[page_id].last_access_time = sys.current_time;
    printf("Done.\n");
}

void print_memory_map()
{
    printf("\n[RAM Map]: ");
    int occupied = 0;
    printf("[");
    for (int i = 0; i < NUM_PHYSICAL_FRAMES; i++)
    {
        if (sys.frames[i].is_occupied)
        {
            printf("X");
            occupied++;
        }
        else
            printf(".");
    }
    printf("] (%d/%d)\n", occupied, NUM_PHYSICAL_FRAMES);

    int compressed_count = 0;
    for (int i = 0; i < NUM_VIRTUAL_PAGES; i++)
        if (sys.page_table[i].is_compressed)
            compressed_count++;
    printf("[Z-RAM ]: %d pages compressed in heap.\n", compressed_count);
}

void print_stats()
{
    printf("\n--- Final Statistics ---\n");
    printf("Total Accesses: %d\n", sys.hits + sys.faults);
    printf("Hits:           %d\n", sys.hits);
    printf("Faults:         %d\n", sys.faults);
    printf("Compressions:   %d\n", sys.compressions);
    printf("Decompressions: %d\n", sys.decompressions);

    long total_comp_size = 0;
    int count = 0;
    for (int i = 0; i < NUM_VIRTUAL_PAGES; i++)
    {
        if (sys.page_table[i].is_compressed)
        {
            total_comp_size += sys.page_table[i].compressed_size;
            count++;
        }
    }

    if (count > 0)
    {
        long orig = count * PAGE_SIZE;
        printf("Compressed RAM Usage: %ld bytes (Original: %ld)\n", total_comp_size, orig);
        printf("Space Saved: %.2f%%\n", 100.0 * (1.0 - (double)total_comp_size / orig));
    }
    else
    {
        printf("No compressed pages.\n");
    }
}