# Moonlight Displays

An iPhone and iPad build of [Moonlight iOS](https://github.com/moonlight-stream/moonlight-ios) with a display selector for [Sunshine](https://github.com/LizardByte/Sunshine).

While streaming from Sunshine, tap the display button in the lower-right corner and choose Display 1 or Display 2. The choices follow Sunshine's capture order and correspond to its Ctrl+Alt+Shift+F1 and F2 shortcuts. Both displays must be enabled to switch between them.

## iPad keyboard

Open the keyboard icon in the lower-left corner during a stream. Windows hardware keyboard mode is enabled by default on iPad and can be switched off in this menu.

- Control, Option and Command send Windows Ctrl, Alt and Win, including their left and right variants. Option+Tab switches Windows apps. Control+Option+M alternates between the first two Sunshine capture outputs, beginning with Display 1 until you make a selection.
- Caps Lock, a dedicated LANGUAGE 1 key, Control+Space and the on-screen 한/영 action send a Right Alt tap for Windows Korean Microsoft IME. Select the Korean IME on the Windows host first. iPadOS can reserve shortcuts before Moonlight receives them.
- The HID 41 compatibility option matches keyboards whose Option key reports the Escape HID usage. Turn this option off if your physical Escape key should send Escape. The software Esc button always sends Escape.
- The horizontal software-keyboard row includes Esc, Ctrl, Alt, Shift, Win, Tab, 한/영, Del, arrows and F1–F12. The Esc button stays visible while the rest of the row scrolls.
- Screen keys work with the software keyboard closed. Use the keyboard menu to show or hide them, switch the Game and PC key profiles, or edit them. Drag to move a key and tap an editing key to change its assignment, size or opacity. Each profile saves a portrait and a landscape placement. The profiles configure screen keys independently of Moonlight's video settings.
- Optional input diagnostics show event counts and numeric key usages during the stream. They do not store typed text or a key history.

## Lightweight playback

**경량 오버레이** is the default on iPad. It suspends the floating screen keys, statistics overlay and key diagnostics. The keyboard and display selectors stay available. Toggle it off from the keyboard menu to restore your overlay preferences.

Playback uses a single Core Media buffer for AV1 or for an H.264/HEVC picture with a single NAL unit. Frames with multiple NAL units still use the existing conversion path. The decoder reuses released frame storage in a cache capped at 1008 KiB, cleared on disconnect and memory warnings. Display callbacks keep running during iPad scroll and control tracking.

Frame statistics are collected only while the statistics overlay is active. Disable the lightweight overlay and enable **Statistics Overlay** to see network loss and average/maximum client frame submission time. The submission time covers client buffer preparation and enqueueing. Hardware decode, display and input latency are separate.

[GitHub Actions](https://github.com/hun-park/moonlight-displays/actions) builds an unsigned IPA for sideloading. The build uses a separate bundle identifier, `com.hunpark.moonlight.displays`.

## Source and build

The build checks out the upstream Moonlight iOS commit `02dc9780496eeeac6d01c8bbdccb8b6fe71ef28a` and its submodules, applies [the display and keyboard patch](moonlight-build/display-switch.patch), and packages the result using [the build script](moonlight-build/build-display-switch-ipa.sh). The [workflow](.github/workflows/moonlight-displays.yml) runs the hardware-keyboard state checks before packaging. The hardware key state and event deduplication were adapted from [OpenParsec](https://github.com/hun-park/OpenParsec).

Moonlight and this modification are available under the GNU General Public License. See [LICENSE](LICENSE).
