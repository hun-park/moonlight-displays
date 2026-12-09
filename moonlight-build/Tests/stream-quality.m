#import "StreamQualityProfile.h"
#include <assert.h>

static void expectQuality(StreamQuality quality, int width, int height, int fps, int bitrate) {
    assert(quality.width == width && quality.height == height);
    assert(quality.frameRate == fps && quality.bitrate == bitrate);
}

int main(void) {
    @autoreleasepool {
        expectQuality(RecommendedStreamQuality(YES, NO), 1920, 1080, 60, 18000);
        expectQuality(RecommendedStreamQuality(NO, NO), 1280, 720, 60, 10000);
        expectQuality(RecommendedStreamQuality(YES, YES), 1280, 720, 30, 6000);
        expectQuality(RecommendedStreamQuality(NO, YES), 1280, 720, 30, 6000);
        assert(StreamQualityProfileFromPreference(0) == StreamQualityProfileAuto);
        assert(StreamQualityProfileFromPreference(1) == StreamQualityProfileAuto);
        assert(StreamQualityProfileFromPreference(2) == StreamQualityProfileManual);
        assert(StreamQualityProfileFromPreference(3) == StreamQualityProfileAuto);

        assert(IsStreamQualityLAN(@"192.168.219.102", NO));
        assert(IsStreamQualityLAN(@"10.0.0.1", NO));
        assert(IsStreamQualityLAN(@"172.31.255.255", NO));
        assert(!IsStreamQualityLAN(@"172.32.0.1", NO));
        assert(!IsStreamQualityLAN(@"192.168.219.102", YES));
        assert(!IsStreamQualityLAN(@"example.org", NO));
        assert(!IsStreamQualityLAN(@"100.64.0.1", NO));
        assert(!IsStreamQualityLAN(@"2001:db8::1", NO));
        assert(!IsStreamQualityLAN(nil, NO));
        assert(!ReducedStreamQualityKey(nil));
        assert(![ReducedStreamQualityKey(@"host-a") isEqualToString:ReducedStreamQualityKey(@"host-b")]);
    }
    return 0;
}
