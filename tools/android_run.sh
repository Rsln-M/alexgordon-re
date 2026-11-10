#!/usr/bin/env bash
# Process-local Android environment; leaves the calling shell/system unchanged.
set -euo pipefail
ag_project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
ag_tools_root="$ag_project_root/port/build-android-tools"
export ANDROID_HOME="$ag_tools_root/sdk"
export ANDROID_SDK_ROOT="$ANDROID_HOME"
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/28.2.13676358"
export ANDROID_USER_HOME="$ag_tools_root/user-home"
export ANDROID_ADB_LOG_PATH="$ag_tools_root/adb.log"
export GRADLE_USER_HOME="$ag_tools_root/gradle-home"
export JAVA_TOOL_OPTIONS="${JAVA_TOOL_OPTIONS:+$JAVA_TOOL_OPTIONS }-Duser.home=$ag_tools_root/user-home"
export PATH="$ag_tools_root/gradle-8.11.1/bin:$ag_tools_root/bootstrap/cmdline-tools/bin:$ANDROID_HOME/platform-tools:$ANDROID_HOME/build-tools/35.0.0:$ANDROID_HOME/cmake/3.22.1/bin:$PATH"
if (( $# == 0 )); then
    printf 'Usage: bash tools/android_run.sh COMMAND [ARGUMENT ...]\n' >&2
    exit 2
fi
exec "$@"
