#include "VideoViewport.h"
#include <assert.h>
#include <math.h>

static void expect_size(CGSize actual, CGFloat width, CGFloat height)
{
    assert(fabs(actual.width - width) < 0.001);
    assert(fabs(actual.height - height) < 0.001);
}

int main(void)
{
    const CGFloat ipadAspect = 1133.0 / 744.0;
    expect_size(VideoSizeFittingViewport(CGSizeMake(1133, 744), ipadAspect), 1133, 744);
    expect_size(VideoSizeFittingViewport(CGSizeMake(2266, 1488), ipadAspect), 2266, 1488);
    expect_size(VideoSizeFittingViewport(CGSizeMake(744, 1133), ipadAspect), 744, 744 / ipadAspect);
    expect_size(VideoSizeFittingViewport(CGSizeMake(1133, 744), 1920.0 / 1080.0), 1133, 637.3125);
    expect_size(VideoSizeFittingViewport(CGSizeMake(1133, 744), 1132.0 / 744.0), 1132, 744);
    expect_size(VideoSizeFittingViewport(CGSizeMake(0, 744), ipadAspect), 0, 0);
    return 0;
}
