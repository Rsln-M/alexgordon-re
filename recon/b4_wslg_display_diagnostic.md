# B4 invisible window / WSLg diagnostic — 2026-11-04

User reports initial-frame correction did not restore visibility; Windows shows
`WARN:COPY MODE`. Full new application output was not supplied.

Read-only inspection of `/mnt/wslg/weston.log`:

```text
[09:54:21.340]   WSL2_SHARED_MEMORY_MOUNT_POINT=/mnt/shared_memory
[09:54:21.340] rdp_allocate_shared_memory: Failed to open "/mnt/shared_memory/{1f4a0ca9-b1ce-4cb0-92ad-75484a7e7d90}" with error: Input/output error
[09:54:21.341] RDP backend: enable_copy_warning_title = 1
```

`/mnt/wslg/versions.txt` reports WSLg1.0.73.2, build2026-05-18,
Weston04d436c7d9a0cd55fa64b6612c7fa678d6fcd077. `/mnt/shared_memory` is absent
in the user distro view; that absence alone does not establish the state of
the WSLg system distro mount. Local log confirms the compositor failed to open
its shared-memory file. No matching warning string found in port source.

Microsoft WSLg maintainer explanation: the warning indicates RAIL pixel copy
instead of VAIL shared-memory transport, independent of Mesa/GPU acceleration:
https://github.com/microsoft/wslg/discussions/312

Matching invisible-window reports and shared-memory errors:
https://github.com/microsoft/wslg/issues/1456
The issue includes both successes and failures with restart/mount workarounds;
do not claim a guaranteed repair. The initial-frame change did not resolve the
reported failure; local WSLg transport failure is the leading diagnosis, not
proof that all application issues are excluded.

Next external action: save WSL work, run `wsl --shutdown` from Windows
PowerShell (stops all WSL distros), reopen Ubuntu and retry the existing launch.
Command semantics: https://learn.microsoft.com/en-us/windows/wsl/basic-commands#shutdown
If persistent, obtain `wsl --version` and the new application startup output;
recheck the new Weston log before proposing host configuration changes.

No GUI launch, shutdown, mount, installation, host change, REA session or Git
mutation performed. No code changes or test reruns in this diagnostic unit.
B4 stays open for visible launch and roll acceptance; B5 unstarted.
