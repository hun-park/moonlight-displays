#include <CoreMedia/CoreMedia.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "PictureNALUnit.h"
#include "VideoFrameStorage.h"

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

static void test_buffer_ownership(void)
{
    StartVideoFrameStorage();
    uint8_t *first = AcquireVideoFrameStorage(1000);
    assert(first);
    memset(first, 0x25, 1000);
    CMBlockBufferRef owner = NULL;
    assert(CreateVideoFrameBlockBuffer(first, 1000, 0, 1000, &owner) == 0);
    CMBlockBufferRef reference = NULL;
    assert(CMBlockBufferCreateWithBufferReference(NULL, owner, 0, 1000, 0, &reference) == 0);
    CFRelease(owner);
    uint8_t *second = AcquireVideoFrameStorage(1000);
    assert(second && second != first);
    uint8_t bytes[1000];
    assert(CMBlockBufferCopyDataBytes(reference, 0, sizeof(bytes), bytes) == 0);
    assert(bytes[0] == 0x25 && bytes[999] == 0x25);
    CFRelease(reference);
    uint8_t *reused = AcquireVideoFrameStorage(1500);
    assert(reused == first);
    ReleaseVideoFrameStorage(second);
    ReleaseVideoFrameStorage(reused);
    StopVideoFrameStorage();
    checks++;
}

static void *exercise_storage(void *context)
{
    (void)context;
    for (size_t i = 0; i < 1000; i++) {
        size_t length = (i % 4 + 1) * 20000;
        uint8_t *storage = AcquireVideoFrameStorage(length);
        assert(storage);
        // The last byte catches rounding and bucket reuse errors under ASan.
        storage[length - 1] = (uint8_t)i;
        assert(storage[length - 1] == (uint8_t)i);
        ReleaseVideoFrameStorage(storage);
    }
    return NULL;
}

static void test_cache_lifecycle(void)
{
    pthread_t workers[4];
    StartVideoFrameStorage();
    for (size_t i = 0; i < 4; i++) {
        assert(pthread_create(&workers[i], NULL, exercise_storage, NULL) == 0);
    }
    for (int i = 0; i < 500; i++) {
        PurgeVideoFrameStorage();
    }
    StopVideoFrameStorage();
    for (size_t i = 0; i < 4; i++) {
        assert(pthread_join(workers[i], NULL) == 0);
    }
    uint8_t *largeBlock = AcquireVideoFrameStorage(2 << 20);
    assert(largeBlock);
    ReleaseVideoFrameStorage(largeBlock);
    StopVideoFrameStorage();
    checks++;
}

static void test_start_code_search(void)
{
    uint8_t bytes[128];
    uint32_t value = 7123;
    for (size_t length = 0; length <= sizeof(bytes); length++) {
        for (size_t i = 0; i < length; i++) {
            value = 1664525u * value + 1013904223u;
            bytes[i] = (uint8_t)(value >> 30);
        }
        for (size_t start = 0; start <= length; start++) {
            const uint8_t *expected = NULL;
            for (size_t i = start; i + 2 < length; i++) {
                if (bytes[i] == 0 && bytes[i + 1] == 0 && bytes[i + 2] == 1) {
                    expected = bytes + i;
                    break;
                }
            }
            assert(FindPictureStartCode(bytes + start, bytes + length) == expected);
        }
    }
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
    test_start_code_search();
    test_buffer_ownership();
    test_cache_lifecycle();
    printf("Passed %u video buffer checks\n", checks);
    return 0;
}
