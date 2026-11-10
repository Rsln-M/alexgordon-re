#!/usr/bin/env bash
# Explicit private debug build; provisioning is separate, never automatic.
set -euo pipefail
ag_project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
ag_tools_root="$ag_project_root/port/build-android-tools"
if [[ -z "${JAVA_HOME:-}" && -x /usr/lib/jvm/java-21-openjdk/bin/java ]]; then
    export JAVA_HOME=/usr/lib/jvm/java-21-openjdk
fi
if [[ ! -x "$ag_tools_root/gradle-8.11.1/bin/gradle" ||
      ! -f "$ag_tools_root/sdk/platforms/android-35/android.jar" ||
      ! -f "$ag_tools_root/sdk/ndk/28.2.13676358/source.properties" ]]; then
    printf 'Android toolchain missing; follow recon/b7_home_setup_proposal.md first.\n' >&2
    exit 2
fi
exec bash "$ag_project_root/tools/android_run.sh" gradle --no-daemon \
    -p "$ag_project_root/port/platform/android" :app:assembleDebug "$@"
