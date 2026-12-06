#include <CoreMedia/CoreMedia.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "PictureNALUnit.h"

static unsigned int checks;

static void expect_rewrite(const uint8_t *picture, size_t length, size_t expectedOffset,
                           const uint8_t *expected, size_t expectedLength)
{
    uint8_t *storage = malloc(length + PicturePrefixHeadroom);
    assert(storage);
    storage[0] = 0xFF;
    memcpy(storage + PicturePrefixHeadroom, picture, length);

    PictureBufferRange range;
    assert(RewriteSinglePictureNALUnit(storage, length, &range));
    assert(range.offset == expectedOffset && range.length == expectedLength);
    assert(memcmp(storage + range.offset, expected, expectedLength) == 0);

    CMBlockBufferRef block = NULL;
    assert(CMBlockBufferCreateWithMemoryBlock(NULL, storage, length + PicturePrefixHeadroom,
                                             kCFAllocatorDefault, NULL, range.offset, range.length,
                                             0, &block) == 0);
    uint8_t *readback = malloc(expectedLength);
    assert(readback);
    assert(CMBlockBufferCopyDataBytes(block, 0, expectedLength, readback) == 0);
    assert(memcmp(readback, expected, expectedLength) == 0);
    free(readback);
    CFRelease(block);
    checks++;
}

static void expect_fallback(const uint8_t *picture, size_t length)
{
    uint8_t *storage = malloc(length + PicturePrefixHeadroom);
    assert(storage);
    storage[0] = 0xFF;
    memcpy(storage + PicturePrefixHeadroom, picture, length);
    PictureBufferRange range = {99, 99};
    assert(!RewriteSinglePictureNALUnit(storage, length, &range));
    assert(range.offset == 99 && range.length == 99);
    assert(storage[0] == 0xFF && memcmp(storage + PicturePrefixHeadroom, picture, length) == 0);
    free(storage);
    checks++;
}

int main(void)
{
    const uint8_t shortPrefix[] = {0, 0, 1, 0x65, 0xA0};
    const uint8_t longPrefix[] = {0, 0, 0, 1, 0x65, 0xA0};
    const uint8_t expected[] = {0, 0, 0, 2, 0x65, 0xA0};
    expect_rewrite(shortPrefix, sizeof(shortPrefix), 0, expected, sizeof(expected));
    expect_rewrite(longPrefix, sizeof(longPrefix), 1, expected, sizeof(expected));

    const uint8_t hevc[] = {0, 0, 0, 1, 0x26, 1, 0, 0, 3, 1};
    const uint8_t expectedHEVC[] = {0, 0, 0, 6, 0x26, 1, 0, 0, 3, 1};
    expect_rewrite(hevc, sizeof(hevc), 1, expectedHEVC, sizeof(expectedHEVC));

    uint8_t longer[260], expectedLonger[261];
    memset(longer, 0x9B, sizeof(longer));
    memset(expectedLonger, 0x9B, sizeof(expectedLonger));
    memcpy(longer, (uint8_t[]){0, 0, 1}, 3);
    memcpy(expectedLonger, (uint8_t[]){0, 0, 1, 1}, 4);
    expect_rewrite(longer, sizeof(longer), 0, expectedLonger, sizeof(expectedLonger));

    const uint8_t mixed[] = {0, 0, 1, 0x65, 0, 0, 0, 1, 0x41};
    const uint8_t slices[] = {0, 0, 0, 1, 0x26, 1, 0, 0, 1, 0x02, 1};
    const uint8_t twoLongPrefixes[] = {0, 0, 0, 1, 0x65, 0xA0, 0, 0, 0, 1, 0x41};
    const uint8_t malformed[] = {0, 0, 0, 1};
    const uint8_t av1[] = {0x12, 0, 0x0A, 0x0C, 0x03};
    expect_fallback(mixed, sizeof(mixed));
    expect_fallback(slices, sizeof(slices));
    expect_fallback(twoLongPrefixes, sizeof(twoLongPrefixes));
    expect_fallback(malformed, sizeof(malformed));
    expect_fallback(av1, sizeof(av1));
    expect_fallback(malformed, 0);
    printf("Passed %u video buffer checks\n", checks);
    return 0;
}
