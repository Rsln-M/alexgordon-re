# B1b setup attempt — 2026-11-02

The user approved the B1a plan with “Implement the plan”, including the proposed
dependency installation and creation of path-b1. These are local environment
observations, not binary analysis or new REA evidence.

## Checkpoint and Git

- HEAD is 7eceea9, `docs: transition Alex Gordon project to Android port`, on
  android-port-planning. B0 is already committed. The initial working tree was
  clean; another B0 checkpoint commit is unnecessary.
- `findmnt -T .git` reports an ext4 mount with `ro`. Ordinary ownership/mode
  bits are not the cause. No permission, ownership, configuration or mount
  changes were attempted.
- The authorized `git switch -c path-b1` failed: creating
  `.git/refs/heads/path-b1.lock` returned `Read-only file system`. No branch was
  created. Restore normal Git metadata writes through the workspace/session
  policy before retrying; do not bypass the sandbox or remount from the agent.

## Dependencies

The exact approved installation was simulated successfully. APT proposed
131 new packages, zero upgrades and zero removals. Transitive packages include
compiler runtime/development support, SDL platform/audio headers, JPEG/PNG/TIFF/
WebP dependencies and GLES/EGL libraries. No package was installed.

Run the approved command in a normal authenticated host terminal:

```bash
sudo apt-get install --no-install-recommends \
  g++=4:15.2.0-5ubuntu1 \
  cmake=4.2.3-2ubuntu2 \
  ninja-build=1.13.2-1 \
  pkg-config=2.5.1-4 \
  libsdl2-dev=2.32.10+dfsg-6 \
  libsdl2-image-dev=2.8.8+dfsg-2 \
  libgles-dev=1.7.0-3 \
  libegl-dev=1.7.0-3
```

The noninteractive installation attempt failed because the sandbox sets
`no new privileges`. The tool-required elevated retry reached sudo but failed
with `interactive authentication is required`. This was an authentication
failure, not an automatic approval-review rejection. No installation ran and
no credentials were requested or supplied.

Return to a session that exposes the installed tools and allows project Git
writes. Do not pass a sudo password through agent tools. If package candidates
change, review a new simulation before revising the pinned installation.

## Remaining work

B1 is BLOCKED at setup, not complete. No port/ directory or viewer code has
been created, compiled or tested. The approved B1a implementation plan remains
the next-work specification. Installation and branch authorization persist;
do not ask again merely because setup must resume.

After tools/Git become available: create path-b1, implement and test the small
SDL2/GLES viewer in port/, and record results per unit. B1a's display probes
could not open X11 or initialize default EGL; successful visible graphics,
resize/input mapping and clean exit remain acceptance requirements. Do not
mark B1 complete based solely on compilation or headless tests. No B2 work is
authorized by completing setup or B1.

Original assets, AlexGordon.exe, frozen src/, framework baselines and all
historical evidence remain untouched.
