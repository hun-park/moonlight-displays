#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "$0")/.." && pwd)"
output_directory="${1:-$repo_root/artifacts}"
mkdir -p "$output_directory"
output_directory="$(cd "$output_directory" && pwd)"

build_directory="$(mktemp -d)"
trap 'rm -rf "$build_directory"' EXIT

xcodebuild -project "$repo_root/Moonlight.xcodeproj" -scheme Moonlight \
    -configuration Release -destination 'generic/platform=iOS' \
    -derivedDataPath "$build_directory/DerivedData" \
    CODE_SIGNING_ALLOWED=NO build

app="$build_directory/DerivedData/Build/Products/Release-iphoneos/Moonlight.app"
test -d "$app"
mkdir "$build_directory/Payload"
ditto "$app" "$build_directory/Payload/Moonlight.app"
plist="$build_directory/Payload/Moonlight.app/Info.plist"
/usr/libexec/PlistBuddy -c 'Set :CFBundleIdentifier com.hunpark.moonlight.displays' "$plist"
plutil -replace CFBundleDisplayName -string 'Moonlight Displays' "$plist"
plutil -replace CFBundleVersion -string "${MOONLIGHT_BUILD_NUMBER:-2}" "$plist"

(cd "$build_directory" && ditto -c -k --keepParent Payload Moonlight-Displays.ipa)
unzip -tq "$build_directory/Moonlight-Displays.ipa"
mv -f "$build_directory/Moonlight-Displays.ipa" "$output_directory/Moonlight-Displays.ipa"
shasum -a 256 "$output_directory/Moonlight-Displays.ipa"
