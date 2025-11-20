#include "memory_system.h"

// Generate specific data patterns
void generate_page_content(char *buffer, int pattern_type)
{
    if (pattern_type == 0)
    {
        // Sparse Page (Zeros)
        memset(buffer, 0, PAGE_SIZE);
    }
    else if (pattern_type == 1)
    {
        // Text Page
        const char *text = "OS_Project_Compression_Demo_";
        int len = strlen(text);
        for (int i = 0; i < PAGE_SIZE; i++)
            buffer[i] = text[i % len];
    }
    else
    {
        // Random Page
        for (int i = 0; i < PAGE_SIZE; i++)
            buffer[i] = rand() % 256;
    }
}

// Run-Length Encoding (RLE)
int compress_page(char *input, char **output_ptr)
{
    char *temp_buf = malloc(PAGE_SIZE * 2);
    int out_idx = 0;

    for (int i = 0; i < PAGE_SIZE; i++)
    {
        int count = 1;
        while (i < PAGE_SIZE - 1 && input[i] == input[i + 1] && count < 255)
        {
            count++;
            i++;
        }
        temp_buf[out_idx++] = input[i];
        temp_buf[out_idx++] = (char)count;
    }

    *output_ptr = realloc(temp_buf, out_idx);
    return out_idx;
}

// RLE Inflate
void decompress_page(char *input, int input_size, char *output)
{
    int out_idx = 0;
    for (int i = 0; i < input_size; i += 2)
    {
        char val = input[i];
        int count = (unsigned char)input[i + 1];
        for (int k = 0; k < count; k++)
        {
            if (out_idx < PAGE_SIZE)
                output[out_idx++] = val;
        }
    }
}