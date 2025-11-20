#include "memory_system.h"

FILE *log_file; // Global definition for logging

void init_logging()
{
    log_file = fopen("sim_data.csv", "w");
    if (log_file)
        fprintf(log_file, "Time,Type,PageID,Size\n");
}

void close_logging()
{
    if (log_file)
        fclose(log_file);
}

int main()
{
    srand(time(NULL));
    initialize_system();
    init_logging();

    printf("=== Compression-Aware Paging Simulator ===\n");

    // Phase 1: Sequential (Compressible)
    printf("\n--- Phase 1: Filling Memory (Zeros) ---\n");
    for (int i = 0; i < 25; i++)
        access_page(i, 0);
    print_memory_map();

    // Phase 2: Random (Uncompressible)
    printf("\n--- Phase 2: Random Load ---\n");
    for (int i = 0; i < 30; i++)
    {
        access_page(rand() % 40, 2);
    }
    print_memory_map();

    // Phase 3: Re-access (Decompression)
    printf("\n--- Phase 3: Re-accessing Old Pages ---\n");
    for (int i = 0; i < 10; i++)
    {
        access_page(i, 0);
    }

    print_stats();
    close_logging();
    return 0;
}