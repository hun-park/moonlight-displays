#import "StreamQualityProfile.h"
#include <assert.h>

static void expectQuality(StreamQuality quality, int width, int height, int fps, int bitrate) {
    assert(quality.width == width && quality.height == height);
    assert(quality.frameRate == fps && quality.bitrate == bitrate);
}

int main(void) {
    @autoreleasepool {
        expectQuality(RecommendedStreamQuality(StreamQualityProfilePC, 2622, 1206, YES, NO), 1920, 1080, 60, 18000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfilePC, 0, 0, NO, NO), 1280, 720, 60, 10000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 1488, 2266, YES, NO), 2266, 1488, 60, 25000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 1206, 2622, YES, NO), 2622, 1206, 60, 25000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 2266, 1488, NO, NO), 1096, 720, 60, 10000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 2622, 1206, NO, NO), 1280, 588, 60, 10000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 2622, 1206, YES, YES), 1280, 588, 30, 6000);
        expectQuality(RecommendedStreamQuality(StreamQualityProfileDevice, 0, 0, YES, NO), 1920, 1080, 60, 18000);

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
