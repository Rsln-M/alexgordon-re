package org.alexgordon.study;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.util.Log;
import android.view.Gravity;
import android.widget.*;
import java.io.*;

/** Data setup runs before SDL starts, so native code never sees a partial import. */
public final class ImportActivity extends Activity {
    private static final int PICK_ZIP = 7;
    private TextView status;
    private Button importButton, startButton, cancelButton;
    private Thread worker;
    private boolean installed;

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setGravity(Gravity.CENTER);
        layout.setPadding(32, 16, 32, 16);
        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        scroll.addView(layout);
        setContentView(scroll);
        status = new TextView(this);
        status.setTextSize(20);
        status.setGravity(Gravity.CENTER);
        layout.addView(status);
        importButton = new Button(this);
        importButton.setText("Import game data (ZIP)");
        importButton.setOnClickListener(v -> pickZip());
        layout.addView(importButton);
        startButton = new Button(this);
        startButton.setText("Start game");
        startButton.setOnClickListener(v -> {
            startButton.setEnabled(false);
            startActivity(new Intent(this, GameActivity.class));
            finish();
        });
        layout.addView(startButton);
        cancelButton = new Button(this);
        cancelButton.setText("Cancel import");
        cancelButton.setOnClickListener(v -> cancelImport());
        layout.addView(cancelButton);
        refresh("This private build contains no game data.\nSelect the ZIP prepared from your own copy.");
    }
    private void refresh(String message) {
        try { installed = AssetInstaller.ready(getFilesDir()); }
        catch (IOException e) { installed = false; message = "Storage error: " + e.getMessage(); }
        status.setText(installed ? message + "\nGame data is installed." : message);
        startButton.setEnabled(installed && worker == null);
        importButton.setEnabled(worker == null);
        cancelButton.setEnabled(worker != null);
    }
    private void pickZip() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        // ZIP MIME labels differ between file providers. The importer validates bytes.
        intent.setType("*/*");
        try { startActivityForResult(intent, PICK_ZIP); }
        catch (android.content.ActivityNotFoundException e) { refresh("No file picker is available on this phone."); }
    }
    @Override protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request != PICK_ZIP) return;
        if (result != RESULT_OK || data == null || data.getData() == null) {
            refresh("Selection cancelled. You can try again.");
            return;
        }
        Uri uri = data.getData();
        worker = new Thread(() -> {
            String message;
            try {
                InputStream stream = getContentResolver().openInputStream(uri);
                if (stream == null) throw new IOException("Cannot open selected ZIP");
                AssetInstaller.install(getFilesDir(), stream, (completed, total) -> {
                    if (completed % 20 == 0 || completed == total) runOnUiThread(() -> {
                        if (!isDestroyed()) status.setText("Importing: " + completed + " / " + total + " files");
                    });
                });
                message = "Import complete. Tap Start game.";
                Log.i("AlexGordon", "Asset import verified and activated");
            } catch (IOException | RuntimeException e) {
                message = "Import failed or cancelled: " + e.getMessage() + "\nSelect a valid ZIP to retry.";
                Log.w("AlexGordon", "Asset import failed", e);
            }
            final String outcome = message;
            runOnUiThread(() -> {
                worker = null;
                if (!isDestroyed()) refresh(outcome);
            });
        }, "AssetImport");
        status.setText("Copying and checking ZIP…");
        importButton.setEnabled(false);
        startButton.setEnabled(false);
        cancelButton.setEnabled(true);
        worker.start();
    }
    private void cancelImport() {
        if (worker != null) {
            worker.interrupt();
            status.setText("Cancelling import…");
            cancelButton.setEnabled(false);
        }
    }
    @Override public void onBackPressed() {
        if (worker != null) cancelImport();
        else super.onBackPressed();
    }
    @Override protected void onDestroy() {
        if (worker != null) worker.interrupt();
        super.onDestroy();
    }
}
