#!/usr/bin/env bash
# Explicit private debug build; provisioning is separate, never automatic.
set -euo pipefail
ag_project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
ag_tools_root="$ag_project_root/port/build-android-tools"
if [[ -z "${JAVA_HOME:-}" ]]; then
    if [[ -x /usr/lib/jvm/java-21-openjdk/bin/java ]]; then
        export JAVA_HOME=/usr/lib/jvm/java-21-openjdk
    elif [[ -x /usr/lib/jvm/java-21-openjdk-amd64/bin/java ]]; then
        export JAVA_HOME=/usr/lib/jvm/java-21-openjdk-amd64
    fi
fi
if [[ ! -x "$ag_tools_root/gradle-8.11.1/bin/gradle" ||
      ! -f "$ag_tools_root/sdk/platforms/android-35/android.jar" ||
      ! -x "$ag_tools_root/sdk/build-tools/35.0.0/aapt2" ||
      ! -f "$ag_tools_root/sdk/ndk/28.2.13676358/source.properties" ]]; then
    printf 'Android toolchain missing; follow recon/b7_home_setup_proposal.md first.\n' >&2
    exit 2
fi
# Use the approved SDK binary instead of implicitly fetching Maven's aapt2.
exec bash "$ag_project_root/tools/android_run.sh" gradle --no-daemon \
    -p "$ag_project_root/port/platform/android" \
    "-Pandroid.aapt2FromMavenOverride=$ag_tools_root/sdk/build-tools/35.0.0/aapt2" \
    :app:assembleDebug "$@"
