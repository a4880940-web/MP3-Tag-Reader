
#include "mp3_reader.h"

#define HEADER_SIZE 10

// Get frame size
uint32_t get_frame_size(unsigned char header[])
{
    return ((uint32_t)header[4] << 24) |
           ((uint32_t)header[5] << 16) |
           ((uint32_t)header[6] << 8) |
           header[7];
}

// Update frame size
void update_frame_size(unsigned char header[], uint32_t size)
{
    header[4] = (size >> 24) & 0xFF;
    header[5] = (size >> 16) & 0xFF;
    header[6] = (size >> 8) & 0xFF;
    header[7] = size & 0xFF;
}

// Update tag size
void update_tag_size(unsigned char header[], uint32_t size)
{
    header[6] = (size >> 21) & 0x7F;
    header[7] = (size >> 14) & 0x7F;
    header[8] = (size >> 7) & 0x7F;
    header[9] = size & 0x7F;
}

// Copy audio data
int copy_audio(FILE *src, FILE *dest)
{
    char buffer[1024];
    size_t bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        if (fwrite(buffer, 1, bytes, dest) != bytes)
            return FAILURE;
    }

    return ferror(src) ? FAILURE : SUCCESS;
}

int edit(char *filename)
{
    FILE *fptr, *temp;

    unsigned char header[10];
    unsigned char frame_header[10];
    unsigned char *data, *new_data;

    char frame_id[5];
    char new_text[1024];
    char temp_filename[512] = {0};

    char *target_id = NULL;

    uint32_t tag_size, frame_size, new_frame_size;
    uint32_t remaining;
    uint32_t new_tag_size = 0;

    int choice, found = 0;
    int ch;

    fptr = NULL;
    temp = NULL;
    data = NULL;
    new_data = NULL;

    // Display menu
    printf("\n1. Title\n");
    printf("2. Artist\n");
    printf("3. Album\n");
    printf("4. Year\n");
    printf("Enter your choice: ");

    scanf("%d", &choice);

    // Select frame ID
    switch (choice)
    {
        case 1: target_id = "TIT2"; break;
        case 2: target_id = "TPE1"; break;
        case 3: target_id = "TALB"; break;
        case 4: target_id = "TYER"; break;

        default:
            printf("Invalid choice\n");
            return FAILURE;
    }

    // Clear input buffer
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("Enter new value: ");
    fgets(new_text, sizeof(new_text), stdin);

    new_text[strcspn(new_text, "\n")] = '\0';

    // Open original file
    fptr = fopen(filename, "rb");

    if (fptr == NULL)
    {
        printf("Unable to open file\n");
        goto cleanup;
    }

    // Create temporary file name
    snprintf(temp_filename, sizeof(temp_filename), "%s.tmp", filename);

    temp = fopen(temp_filename, "wb");

    if (temp == NULL)
    {
        printf("Unable to create temporary file\n");
        goto cleanup;
    }

    // Read ID3 header
    if (fread(header, 1, 10, fptr) != 10)
        goto cleanup;

    if (memcmp(header, "ID3", 3) != 0 ||
        header[3] != 3 || header[4] != 0)
    {
        printf("Invalid ID3v2.3.0 file\n");
        goto cleanup;
    }

    if (header[5] & 0xE0)
    {
        printf("Unsupported ID3 header flags\n");
        goto cleanup;
    }

    // Calculate tag size
    tag_size = ((uint32_t)header[6] << 21) |
               ((uint32_t)header[7] << 14) |
               ((uint32_t)header[8] << 7) |
               header[9];

    // Write header temporarily
    if (fwrite(header, 1, 10, temp) != 10)
        goto cleanup;

    remaining = tag_size;

    // Read frames
    while (remaining >= 10)
    {
        if (fread(frame_header, 1, 10, fptr) != 10)
            goto cleanup;

        remaining -= 10;

        if (frame_header[0] == 0)
            break;

        // Get frame ID
        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';

        // Get frame size
        frame_size = get_frame_size(frame_header);

        if (frame_size > remaining)
            goto cleanup;

        data = malloc(frame_size ? frame_size : 1);

        if (data == NULL)
            goto cleanup;

        if (fread(data, 1, frame_size, fptr) != frame_size)
            goto cleanup;

        remaining -= frame_size;

        // Check selected frame
        if (strcmp(frame_id, target_id) == 0)
        {
            if ((frame_header[8] & 0x20) ||
                (frame_header[9] & 0xE0) ||
                frame_size < 1 || data[0] != 0)
            {
                printf("Unsupported frame format\n");
                goto cleanup;
            }

            // Create new frame data
            new_frame_size = strlen(new_text) + 1;

            new_data = malloc(new_frame_size);

            if (new_data == NULL)
                goto cleanup;

            new_data[0] = 0;
            strcpy((char *)new_data + 1, new_text);

            // Update frame size
            update_frame_size(frame_header, new_frame_size);

            fwrite(frame_header, 1, 10, temp);
            fwrite(new_data, 1, new_frame_size, temp);

            new_tag_size += 10 + new_frame_size;

            free(new_data);
            new_data = NULL;

            found = 1;
        }
        else
        {
            // Copy unchanged frame
            fwrite(frame_header, 1, 10, temp);
            fwrite(data, 1, frame_size, temp);

            new_tag_size += 10 + frame_size;
        }

        free(data);
        data = NULL;
    }

    // Skip remaining padding
    while (remaining > 0)
    {
        ch = fgetc(fptr);

        if (ch != 0)
            goto cleanup;

        remaining--;
    }

    if (found == 0)
    {
        printf("Frame not found\n");
        goto cleanup;
    }

    // Update tag size
    update_tag_size(header, new_tag_size);

    fseek(temp, 0, SEEK_SET);
    fwrite(header, 1, 10, temp);

    // Copy original audio
    fseek(temp, 0, SEEK_END);

    if (copy_audio(fptr, temp) == FAILURE)
        goto cleanup;

    fclose(fptr);
    fclose(temp);

    fptr = NULL;
    temp = NULL;

    // Replace original file
    if (rename(temp_filename, filename) != 0)
        goto cleanup;

    printf("Tag updated successfully\n");

    return SUCCESS;

cleanup:

    free(data);
    free(new_data);

    if (fptr != NULL)
        fclose(fptr);

    if (temp != NULL)
        fclose(temp);

    if (temp_filename[0] != '\0')
        remove(temp_filename);

    return FAILURE;
}
