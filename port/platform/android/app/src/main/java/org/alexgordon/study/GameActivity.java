package org.alexgordon.study;

import android.graphics.Color;
import android.os.Bundle;
import android.util.Log;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.ViewGroup;
import android.widget.TextView;
import java.io.File;
import java.io.IOException;
import org.libsdl.app.SDLActivity;

/** Platform shell; native B7d touch UI, lifecycle recovery remains B7e. */
public final class GameActivity extends SDLActivity {
    private boolean missingAssets;
    private AssetInstaller.DataLock dataLock;

    @Override
    protected String[] getLibraries() {
        return new String[] {"c++_shared", "SDL2", "SDL2_image", "SDL2_mixer", "tinyxml2", "main"};
    }

    @Override
    protected String[] getArguments() {
        // Native code derives the allowed save root from SDL's private storage
        // path and resolves Android storage aliases before validating writes.
        return new String[] {"--asset-root", new File(getFilesDir(), "game").getAbsolutePath()};
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        if (mBrokenLibraries || mLayout == null) return;
        try {
            dataLock = AssetInstaller.lock(getFilesDir());
            if (!AssetInstaller.ready(getFilesDir())) throw new IOException("Import game data first");
        } catch (IOException e) {
            android.widget.Toast.makeText(this, e.getMessage(), android.widget.Toast.LENGTH_LONG).show();
            finish();
            return;
        }
        missingAssets = !new File(getFilesDir(), "game/data/maps/map1-1.map").isFile();
        if (missingAssets) {
            TextView notice = new TextView(this);
            notice.setText("Game assets are not installed.\n\nThis private build contains no game data.\nPress Back to exit.");
            notice.setTextSize(22);
            notice.setTextColor(Color.WHITE);
            notice.setBackgroundColor(Color.rgb(20, 25, 35));
            notice.setGravity(Gravity.CENTER);
            notice.setPadding(32, 24, 32, 24);
            mLayout.addView(notice, new ViewGroup.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
            Log.i("AlexGordon", "Missing-assets screen displayed");
        }
    }

    @Override
    protected void onDestroy() {
        // SDL must finish reading assets before another process can replace them.
        try { super.onDestroy(); }
        finally {
            if (dataLock != null) {
                try { dataLock.close(); } catch (IOException e) { Log.w("AlexGordon", "Data lock close", e); }
                dataLock = null;
            }
        }
    }

    @Override
    public void onBackPressed() {
        if (missingAssets || mBrokenLibraries) finish();
        else {
            // Gesture/system Back follows the same native menu path as a key.
            SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_BACK);
            SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_BACK);
        }
    }
}
