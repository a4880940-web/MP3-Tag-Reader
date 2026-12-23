#include "mp3_reader.h"

int read_frames(FILE *fptr, uint32_t tag_size, MP3Tag *tag)
{
    char frame_id[5];
    unsigned char size_bytes[4];
    unsigned char flags[2];
    unsigned char *data;

    uint32_t frame_size;
    uint32_t remaining = tag_size;

    while (remaining >= 10)
    {
        // Read frame ID
        if (fread(frame_id, 1, 4, fptr) != 4)
            return FAILURE;

        remaining -= 4;
        frame_id[4] = '\0';

        // Check padding
        if (frame_id[0] == '\0')
            break;

        // Read frame size
        if (fread(size_bytes, 1, 4, fptr) != 4)
            return FAILURE;

        remaining -= 4;

        frame_size = ((uint32_t)size_bytes[0] << 24) |
                     ((uint32_t)size_bytes[1] << 16) |
                     ((uint32_t)size_bytes[2] << 8)  |
                      (uint32_t)size_bytes[3];

        // Read flags
        if (fread(flags, 1, 2, fptr) != 2)
            return FAILURE;

        remaining -= 2;

        // Validate frame size
        if (frame_size > remaining)
            return FAILURE;

        if (frame_size == 0)
            continue;

        data = malloc((size_t)frame_size + 1);

        if (data == NULL)
            return FAILURE;

        // Read frame data
        if (fread(data, 1, frame_size, fptr) != frame_size)
        {
            free(data);
            return FAILURE;
        }

        remaining -= frame_size;
        data[frame_size] = '\0';

        // Store text frames using encoding 0
        if (frame_id[0] == 'T' && frame_size > 1 &&
            data[0] == 0 && !(flags[1] & 0xE0))
        {
            if (strcmp(frame_id, "TIT2") == 0)
                snprintf(tag->title, sizeof(tag->title), "%s", data + 1);

            else if (strcmp(frame_id, "TPE1") == 0)
                snprintf(tag->artist, sizeof(tag->artist), "%s", data + 1);

            else if (strcmp(frame_id, "TALB") == 0)
                snprintf(tag->album, sizeof(tag->album), "%s", data + 1);

            else if (strcmp(frame_id, "TYER") == 0)
                snprintf(tag->year, sizeof(tag->year), "%s", data + 1);

            else if (strcmp(frame_id, "TCON") == 0)
                snprintf(tag->genre, sizeof(tag->genre), "%s", data + 1);
        }

        // Store comment frame using encoding 0
        else if (strcmp(frame_id, "COMM") == 0 &&
                 frame_size >= 5 && data[0] == 0 &&
                 !(flags[1] & 0xE0))
        {
            unsigned char *description =
                memchr(data + 4, '\0', frame_size - 4);

            if (description != NULL)
            {
                snprintf(tag->comment, sizeof(tag->comment),
                         "%s", description + 1);
            }
        }

        free(data);
    }

    return SUCCESS;
}
