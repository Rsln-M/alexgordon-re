# B7c manual transfer and device acceptance

Status — 2026-11-10: **user reports all checks passed; B7c accepted**.
This is user-reported phone acceptance, not agent-observed execution or supplied
diagnostic logs. See [completion](b7c_completion.md). The checklist below is
retained for reference; no ADB is needed.

## 1. Prepare the game-data ZIP on home Linux

From the repository root, choose an existing output directory outside both
the repository and the original game directory. For example, if Downloads exists:

```sh
python3 tools/b7c_prepare_assets.py \
  --asset-root "/home/ruslan/Alex Gordon v1.0.3 RUS" \
  --output "/home/ruslan/Downloads/alexgordon-data-b7c.zip"
```

The helper reads only `data/`, writes a ZIP containing a SHA-256/size manifest
and the data files, and refuses existing output names. Root profiles, saves,
EXE and DLL files are excluded. Do not ZIP the entire game directory with a
file manager: the importer needs the helper's manifest and exact `data/` paths.
The read-only local corpus check found2364 files/100234932 bytes. Their names
and hashes are verified again when you prepare and import the archive.

## 2. Transfer and import

- Manually transfer the ZIP and this APK to the phone:
  `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`.
- Install the APK as an **update** to the existing study app. Keep the existing
  installation so its app-private settings/saves are retained.
- Open **Alex Gordon Study**. The setup screen offers **Import game data (ZIP)**.
  Choose the transferred ZIP through the system picker. It can be in Downloads;
  it does not need to be inside Android/data.
- Wait for **Import complete**, then tap **Start game**. Verify that the Russian
  menu and level render. B7c does not add movement buttons; those are B7d.

No storage permission should be requested. The selected ZIP is copied into
private staging storage; extracted data is hash-checked and activated only
after all files pass. Leave room for the ZIP and extracted data, plus16MiB.
Reimport also retains the installed data until the replacement is verified.
The game must be closed before reimporting. Failure or cancellation retains
the previous installed data and all saves/settings.

## 3. Persistence and recovery checklist

1. Cancel the picker once; verify you can retry. During an import, **Cancel
   import** or Back requests cancellation; wait for the result before retrying.
2. Import a non-ZIP file once; verify a readable error and retry. Then import
   the helper's ZIP and start the game successfully.
3. In **Настройки**, tap the left/right half of a volume row to change it, then
   **Применить**. Quit through **Выход**, relaunch, and verify that value remains.
4. Start **Новая игра**, tap **Меню** at top right, then **Сохранить**. Quit and
   relaunch. Confirm **Продолжить** is available and loads successfully. Saves
   resume at a checkpoint; they do not preserve an arbitrary exact position.
5. Close the app fully, reopen it, and tap **Start game**. No reimport should be
   necessary. If desired, reimport the same ZIP while the game is closed and
   verify the settings and **Продолжить** remain available afterward.

Report which checks passed and any error text. A screenshot of a failure or
Android crash dialog is useful if one appears. Device properties/logs remain
unverified unless supplied; prior APK alignment checks do not prove16KiB
device execution. Gameplay movement, background/audio/GLES recovery and
cross-platform runtime comparison remain B7d/e.
