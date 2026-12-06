# Moonlight Displays

An iPhone and iPad build of [Moonlight iOS](https://github.com/moonlight-stream/moonlight-ios) with a display selector for [Sunshine](https://github.com/LizardByte/Sunshine).

While streaming from Sunshine, tap the display button in the lower-right corner and choose Display 1 or Display 2. The choices follow Sunshine's capture order and correspond to its Ctrl+Alt+Shift+F1 and F2 shortcuts. Both displays must be enabled to switch between them.

[GitHub Actions](https://github.com/hun-park/moonlight-displays/actions) builds an unsigned IPA for sideloading. The build uses a separate bundle identifier, `com.hunpark.moonlight.displays`.

## Source and build

The build checks out the upstream Moonlight iOS commit `02dc9780496eeeac6d01c8bbdccb8b6fe71ef28a` and its submodules, applies [the display selector patch](moonlight-build/display-switch.patch), and packages the result using [the build script](moonlight-build/build-display-switch-ipa.sh). The [workflow](.github/workflows/moonlight-displays.yml) records these steps.

Moonlight and this modification are available under the GNU General Public License. See [LICENSE](LICENSE).
