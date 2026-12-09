#import "SoftwareKeyboardText.h"
#include <assert.h>

int main(void) {
    @autoreleasepool {
        // Korean keyboards may report these replacements without a marked range.
        for (NSString *draft in @[@"ㅈ", @"자", @"잘", @"잘되", @"잘되네",
                                   @"여", @"여저", @"여전", @"여전히", @"한글.", @"한글abc", @"한"]) {
            assert(SoftwareKeyboardShouldBufferHangul(draft));
        }
        for (NSString *committed in @[@"", @"hello", @"0", @"🙂", @"잘 ", @"여전히\u00A0", @"한글\n"]) {
            assert(!SoftwareKeyboardShouldBufferHangul(committed));
        }
    }
    return 0;
}
