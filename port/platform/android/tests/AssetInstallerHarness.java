package org.alexgordon.study;

import java.io.*;

/** Host runner exercises the exact importer used by the APK, without Android stubs. */
public final class AssetInstallerHarness {
    @SuppressWarnings("try")
    public static void main(String[] args) throws Exception {
        File root = new File(args[1]);
        if (args[0].equals("ready")) {
            System.out.println(AssetInstaller.ready(root));
            return;
        }
        if (args[0].equals("busy")) {
            try (AssetInstaller.DataLock lock = AssetInstaller.lock(root)) {
                AssetInstaller.install(root, new FileInputStream(args[2]), (a, b) -> { });
            }
        } else {
            AssetInstaller.install(root, new FileInputStream(args[2]), (a, b) -> {
                if (args[0].equals("interrupt") && a == 1) Thread.currentThread().interrupt();
            }, args[0].equals("lowspace") ? file -> 0L : File::getUsableSpace);
        }
        if (!AssetInstaller.ready(root)) throw new AssertionError("Import did not become ready");
        System.out.println("PASS");
    }
}
