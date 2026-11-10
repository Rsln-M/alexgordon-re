package org.alexgordon.study;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.channels.FileChannel;
import java.nio.channels.FileLock;
import java.nio.channels.OverlappingFileLockException;
import java.nio.file.*;
import java.security.*;
import java.util.*;
import java.util.zip.*;

/** Portable platform policy, independent of Android APIs for host testing. */
public final class AssetInstaller {
    public static final String MANIFEST = "alexgordon-assets.tsv";
    private static final long MAX_TOTAL = 512L * 1024 * 1024;
    private static final long MAX_FILE = 128L * 1024 * 1024;
    private static final int MAX_FILES = 10000, MAX_MANIFEST = 2 * 1024 * 1024;
    private static final String[] REQUIRED = {"data/maps/map1-1.map", "data/data.xml",
        "data/Resources.dtm", "data/game_menu.ini", "data/images/menu/loading_back.jpg"};
    public interface Progress { void update(int completed, int total); }
    public static final class DataLock implements AutoCloseable {
        private final FileChannel channel;
        private final FileLock lock;
        private DataLock(File root) throws IOException {
            channel = FileChannel.open(new File(root, "game-data.lock").toPath(),
                StandardOpenOption.CREATE, StandardOpenOption.WRITE, LinkOption.NOFOLLOW_LINKS);
            try {
                lock = channel.tryLock();
                if (lock == null) throw new IOException("Close the running game before importing or starting again");
            } catch (IOException | OverlappingFileLockException e) {
                channel.close();
                throw new IOException("Game data is currently in use", e);
            }
        }
        @Override public void close() throws IOException { try { lock.release(); } finally { channel.close(); } }
    }
    public static DataLock lock(File privateRoot) throws IOException { return new DataLock(canonicalRoot(privateRoot)); }
    private static final class Entry {
        final long size; final String hash;
        Entry(long size, String hash) { this.size = size; this.hash = hash; }
    }

    private static void checkInterrupted() throws IOException {
        if (Thread.currentThread().isInterrupted()) throw new InterruptedIOException("Import cancelled");
    }
    private static MessageDigest sha256() {
        try { return MessageDigest.getInstance("SHA-256"); }
        catch (NoSuchAlgorithmException e) { throw new AssertionError(e); }
    }
    private static String hex(byte[] bytes) {
        StringBuilder s = new StringBuilder();
        for (byte b : bytes) s.append(String.format(Locale.ROOT, "%02x", b & 255));
        return s.toString();
    }
    private static void validName(String name) throws IOException {
        if (!name.startsWith("data/") || name.length() > 1024 || name.indexOf('\\') >= 0
                || name.indexOf(':') >= 0) throw new IOException("Unsupported archive path");
        for (char c : name.toCharArray())
            if (c < 32 || c == 127) throw new IOException("Control character in filename");
        for (String part : name.split("/", -1))
            if (part.isEmpty() || part.equals(".") || part.equals(".."))
                throw new IOException("Unsafe archive path");
        String lower = name.toLowerCase(Locale.ROOT);
        if (lower.endsWith(".exe") || lower.endsWith(".dll")) throw new IOException("Original binaries are not data");
    }
    private static Map<String, Entry> parse(byte[] bytes) throws IOException {
        String text;
        try { text = StandardCharsets.UTF_8.newDecoder().decode(java.nio.ByteBuffer.wrap(bytes)).toString(); }
        catch (java.nio.charset.CharacterCodingException e) { throw new IOException("Invalid manifest encoding", e); }
        String[] lines = text.split("\n", -1);
        if (lines.length < 3 || !lines[0].equals("AG-ASSETS-1") || !lines[lines.length - 1].isEmpty())
            throw new IOException("Unsupported manifest");
        Map<String, Entry> entries = new LinkedHashMap<>();
        Set<String> folded = new HashSet<>();
        long total = 0;
        for (int i = 1; i < lines.length - 1; ++i) {
            String[] fields = lines[i].split("\t", -1);
            if (fields.length != 3 || !fields[0].matches("[0-9a-f]{64}") || !fields[1].matches("[0-9]{1,10}"))
                throw new IOException("Invalid manifest entry");
            validName(fields[2]);
            long size = Long.parseLong(fields[1]);
            total += size;
            if (size > MAX_FILE || total > MAX_TOTAL || entries.size() >= MAX_FILES)
                throw new IOException("Archive exceeds import limits");
            if (!folded.add(fields[2].toLowerCase(Locale.ROOT))) throw new IOException("Duplicate data path");
            entries.put(fields[2], new Entry(size, fields[0]));
        }
        for (String name : REQUIRED)
            if (!entries.containsKey(name)) throw new IOException("Missing required startup data: " + name);
        return entries;
    }
    private static byte[] readManifest(ZipInputStream zip) throws IOException {
        ByteArrayOutputStream bytes = new ByteArrayOutputStream();
        byte[] buffer = new byte[8192];
        int n;
        while ((n = zip.read(buffer)) != -1) {
            checkInterrupted();
            if (bytes.size() + n > MAX_MANIFEST) throw new IOException("Manifest too large");
            bytes.write(buffer, 0, n);
        }
        return bytes.toByteArray();
    }
    private static boolean complete(File game) {
        if (Files.isSymbolicLink(game.toPath()) || !Files.isRegularFile(new File(game, ".assets-ready").toPath(), LinkOption.NOFOLLOW_LINKS)) return false;
        for (String name : REQUIRED) {
            Path path = new File(game, name).toPath();
            if (!Files.isRegularFile(path, LinkOption.NOFOLLOW_LINKS)) return false;
            for (Path parent = path.getParent(); parent != null && !parent.equals(game.toPath()); parent = parent.getParent())
                if (Files.isSymbolicLink(parent)) return false;
        }
        return true;
    }
    private static void remove(File file) throws IOException {
        Path path = file.toPath();
        if (Files.isDirectory(path, LinkOption.NOFOLLOW_LINKS)) {
            File[] children = file.listFiles();
            if (children == null) throw new IOException("Cannot list temporary import directory");
            for (File child : children) remove(child);
        }
        Files.deleteIfExists(path);
    }
    private static File canonicalRoot(File root) throws IOException {
        File result = root.getCanonicalFile();
        if (!result.isDirectory()) throw new IOException("Private storage unavailable");
        return result;
    }
    /** Restore the old installation if the process stopped between directory renames. */
    public static synchronized boolean ready(File privateRoot) throws IOException {
        File root = canonicalRoot(privateRoot);
        File game = new File(root, "game"), backup = new File(root, "game-backup");
        if (!complete(game) && complete(backup)) {
            remove(game);
            if (!backup.renameTo(game)) throw new IOException("Cannot recover installed data");
        }
        return complete(game);
    }
    /** Owns input. Promotes only a completely verified set; never touches files/saves. */
    public static synchronized void install(File privateRoot, InputStream input, Progress progress) throws IOException {
        install(privateRoot, input, progress, File::getUsableSpace);
    }
    @SuppressWarnings("try") // Holding this resource excludes concurrent game readers.
    static synchronized void install(File privateRoot, InputStream input, Progress progress,
                                    java.util.function.ToLongFunction<File> usableSpace) throws IOException {
        // Close provider streams even if preparation fails before ZIP decoding.
        try (InputStream owned = input) {
            File root = canonicalRoot(privateRoot);
            try (DataLock dataLock = lock(root)) {
                installLocked(root, owned, progress, usableSpace);
            }
        }
    }
    private static void installLocked(File root, InputStream owned, Progress progress,
                                      java.util.function.ToLongFunction<File> usableSpace) throws IOException {
        ready(root);
        File game = new File(root, "game"), backup = new File(root, "game-backup");
        File stage = new File(root, "game-import");
        remove(stage);
        if (!stage.mkdir()) throw new IOException("Cannot create staging directory");
        try {
            File archive = new File(stage, "import.zip");
            try (OutputStream copy = Files.newOutputStream(archive.toPath(), StandardOpenOption.CREATE_NEW)) {
                byte[] buffer = new byte[65536];
                long size = 0;
                int n;
                while ((n = owned.read(buffer)) != -1) {
                    checkInterrupted();
                    size += n;
                    if (size > MAX_TOTAL) throw new IOException("ZIP exceeds import limit");
                    if (usableSpace.applyAsLong(root) < n + 16L * 1024 * 1024)
                        throw new IOException("Not enough free internal storage");
                    copy.write(buffer, 0, n);
                }
            }
            // ZipFile requires a complete central directory; ZipInputStream also
            // verifies local-entry CRCs while extracting. Neither alone does both.
            try (ZipFile directory = new ZipFile(archive);
                 ZipInputStream zip = new ZipInputStream(new FileInputStream(archive), StandardCharsets.UTF_8)) {
                ZipEntry first = zip.getNextEntry();
                if (first == null || !first.getName().equals(MANIFEST) || first.isDirectory())
                    throw new IOException("Use a ZIP made by b7c_prepare_assets.py");
                byte[] manifest = readManifest(zip);
                Map<String, Entry> expected = parse(manifest);
                if (directory.size() != expected.size() + 1) throw new IOException("ZIP directory count mismatch");
                Set<String> centralNames = new HashSet<>();
                Enumeration<? extends ZipEntry> central = directory.entries();
                while (central.hasMoreElements()) {
                    ZipEntry item = central.nextElement();
                    String name = item.getName();
                    if (!centralNames.add(name) || item.isDirectory()) throw new IOException("Duplicate ZIP directory entry");
                    if (name.equals(MANIFEST)) {
                        if (item.getSize() != manifest.length) throw new IOException("Manifest size mismatch");
                    } else if (!expected.containsKey(name) || item.getSize() != expected.get(name).size) {
                        throw new IOException("ZIP directory disagrees with manifest");
                    }
                }
                long total = 0;
                for (Entry e : expected.values()) total += e.size;
                if (usableSpace.applyAsLong(root) < total + 16L * 1024 * 1024)
                    throw new IOException("Not enough free internal storage");
                Set<String> seen = new HashSet<>();
                byte[] buffer = new byte[65536];
                ZipEntry entry;
                while ((entry = zip.getNextEntry()) != null) {
                    checkInterrupted();
                    String name = entry.getName();
                    validName(name);
                    Entry wanted = expected.get(name);
                    if (entry.isDirectory() || wanted == null || !seen.add(name))
                        throw new IOException("Unexpected or duplicate archive entry");
                    File target = new File(stage, name).getCanonicalFile();
                    if (!target.toPath().startsWith(stage.getCanonicalFile().toPath()))
                        throw new IOException("Archive path escapes staging");
                    Files.createDirectories(target.toPath().getParent());
                    MessageDigest digest = sha256();
                    long size = 0;
                    try (OutputStream out = Files.newOutputStream(target.toPath(), StandardOpenOption.CREATE_NEW)) {
                        int n;
                        while ((n = zip.read(buffer)) != -1) {
                            checkInterrupted();
                            size += n;
                            if (size > wanted.size) throw new IOException("Expanded file exceeds manifest size");
                            digest.update(buffer, 0, n);
                            out.write(buffer, 0, n);
                        }
                    }
                    if (size != wanted.size || !hex(digest.digest()).equals(wanted.hash))
                        throw new IOException("Data checksum mismatch: " + name);
                    progress.update(seen.size(), expected.size());
                }
                if (seen.size() != expected.size()) throw new IOException("Archive is missing data files");
                Files.write(new File(stage, ".assets-ready").toPath(), manifest, StandardOpenOption.CREATE_NEW);
            }
            Files.delete(archive.toPath());
            checkInterrupted();
            remove(backup);
            boolean hadGame = Files.exists(game.toPath(), LinkOption.NOFOLLOW_LINKS);
            if (hadGame && !game.renameTo(backup)) throw new IOException("Cannot preserve installed data");
            if (!stage.renameTo(game)) {
                if (hadGame && !backup.renameTo(game)) throw new IOException("Import promotion failed; old data retained in backup");
                throw new IOException("Cannot activate imported data");
            }
            // Promotion is committed. Backup cleanup can be retried next import.
            try { remove(backup); } catch (IOException ignored) { }
        } finally {
            remove(stage);
        }
    }
}
